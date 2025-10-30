#ifndef OBJ_PTR_HPP
#define OBJ_PTR_HPP

#include "object_fwd.hpp"

#include <algorithm>
#include <memory>
#include <unordered_map>
#include <mutex>
#include <atomic>
#include <stdexcept>
#include <type_traits>
#include <vector>
#include <typeindex>
#include <iostream>
#include <random>

struct RegistryEntry {
    std::shared_ptr<Object> obj;
    std::type_index type; 

    RegistryEntry(std::shared_ptr<Object> o, std::type_index t) 
        : obj(std::move(o)), type(t) {}
};

// ===== ctor_key to enforce construction rules for derrived classes =====
struct ctor_key { 
    int32_t instance_id;
private: 
    ctor_key(int32_t instance_id) : instance_id(instance_id) {} 
    friend class obj_registry; 
};

template <typename T>
class obj_ptr {
    static_assert(std::is_base_of<Object, T>::value, "T must derive from Object");
public:
    obj_ptr() = default;
    explicit obj_ptr(std::weak_ptr<T> w) : wptr_(std::move(w)) {}

    template <typename U,
              typename = std::enable_if_t<std::is_base_of_v<T, U>>>
    obj_ptr(const obj_ptr<U>& other) : wptr_(other.wptr_) {}

    std::shared_ptr<T> lock() const { return wptr_.lock(); }
    bool expired() const { return wptr_.expired();}
    std::type_index get_type_index() const { return typeid(T); }

    T* operator->() const {
        auto s = wptr_.lock();
        if (!s) throw std::runtime_error("obj_ptr: object expired");
        return s.get();
    }

    T& operator*() const {
        auto s = wptr_.lock();
        if (!s) throw std::runtime_error("obj_ptr: object expired");
        return *s;
    }

    // T* get() const {
    //     auto s = wptr_.lock();
    //     return s ? s.get() : nullptr;
    // }

    // ===== obj_ptr overloads =====
    operator bool() const {
        auto sp = wptr_.lock();
        return sp && *sp;
    }

    bool operator==(const obj_ptr<T>& rhs) {
        auto l = lock();
        auto r = rhs.lock();

        if (!l && !r) return true;
        if (!l || !r) return false;

        return *l == *r;
    }

    bool operator!=(const obj_ptr<T>& rhs) {
        return !(*this == rhs);
    }


private:
    std::weak_ptr<T> wptr_;
};

template <typename T>
std::ostream& operator<<(std::ostream& os, const obj_ptr<T>& ptr) {
    if (auto sp = ptr.lock()) {
        return os << *sp;
    } else {
        return os << "[expired obj_ptr]";
    }
}

// ===== obj_ptr casts =====
template <typename To, typename From>
obj_ptr<To> dynamic_obj_cast(const obj_ptr<From>& from) {
    static_assert(std::is_base_of_v<Object, To>, "To must derive from Object");
    static_assert(std::is_base_of_v<Object, From>, "From must derive from Object");

    if (auto sp = from.lock()) {
        if (auto casted = std::dynamic_pointer_cast<To>(sp)) {
            return obj_ptr<To>(casted);
        }
    }
    return obj_ptr<To>{};
}

template <typename To, typename From>
obj_ptr<To> static_obj_cast(const obj_ptr<From>& from) {
    static_assert(std::is_base_of_v<Object, To>, "To must derive from Object");
    static_assert(std::is_base_of_v<Object, From>, "From must derive from Object");

    if (auto sp = from.lock()) {
        return obj_ptr<To>(std::static_pointer_cast<To>(sp));
    }
    return obj_ptr<To>{};
}

struct obj_deleter {
    void operator()(Object* p) const;
};

class obj_registry {
public:

    static obj_registry& instance() {
        static obj_registry inst;
        return inst;
    }

    // ===== Make Object =====
    template <typename T, typename... Args>
    obj_ptr<T> make_obj(Args&&... args) {
        static_assert(std::is_base_of<Object, T>::value, "T must derive from Object");

        std::lock_guard<std::mutex> lk(mutex_);
        int id = next_id_++;

        std::shared_ptr<T> sp(new T(std::forward<Args>(args)..., ctor_key{id}), obj_deleter{});
        registry_.emplace(id, RegistryEntry(sp, typeid(T)));
        type_registry_[typeid(T)].push_back(sp);

        return obj_ptr<T>(std::weak_ptr<T>(sp));
    }

    template <typename T>
    obj_ptr<T> deserialize_obj(const std::string& source) {
        static_assert(std::is_base_of<Object, T>::value, "T must derive from Object");

        std::lock_guard<std::mutex> lk(mutex_);
        int id = next_id_++;

        std::shared_ptr<T> sp(new T(T::deserialize(source, ctor_key{id})), obj_deleter{});
        registry_.emplace(id, RegistryEntry(sp, typeid(T)));
        type_registry_[typeid(T)].push_back(sp);

        return obj_ptr<T>(std::weak_ptr<T>(sp));
    }
    
    void destroy_obj(int32_t id) {
        std::lock_guard<std::mutex> lk(mutex_);
        auto it = registry_.find(id);
        if (it == registry_.end()) {
            std::cout << "DIDN'T DELETE\n";
            return;
        }

        auto& entry = it->second;
        auto entry_type = entry.type;
        auto& vec = type_registry_[entry_type];
        vec.erase(std::remove(vec.begin(), vec.end(), entry.obj), vec.end());
        
        entry.obj.reset();
        registry_.erase(it);
    }

    template <typename T>
    void destroy_obj(const obj_ptr<T>& handle) {
        if (auto sp = handle.lock()) 
            instance().destroy_obj(handle->get_instance_id());
    }

    void queue_destroy(int32_t id) {
        std::lock_guard<std::mutex> lk(mutex_);
        destroy_queue_.push_back(id);
    }

    template <typename T>
    void queue_destroy(const obj_ptr<T>& handle) {
        if (auto sp = handle.lock()) {
            int32_t id = handle->get_instance_id();
            queue_destroy(id);
        }
    }

    void process_destroy_queue() {
        std::vector<int> to_destroy;
        {
            std::lock_guard<std::mutex> lk(mutex_);
            to_destroy.swap(destroy_queue_);
        }

        for (int id : to_destroy) {
            destroy_obj(id);
        }
    }

    template <typename T>
    obj_ptr<T> find_any_object_by_type() {
        std::lock_guard<std::mutex> lk(mutex_);

        auto it = type_registry_.find(typeid(T));
        if (it == type_registry_.end()) return obj_ptr<T>();

        auto vec = it->second;
        if (vec.size() == 0) return obj_ptr<T>();

        static std::random_device rd;
        static std::mt19937 gen(rd());

        std::uniform_int_distribution<size_t> dist(0, vec.size() - 1);
        return make_obj_from_shared<T>(vec[dist(gen)]); 
    }

    template <typename T>
    obj_ptr<T> find_first_object_by_type() {
        std::lock_guard<std::mutex> lk(mutex_);

        auto it = type_registry_.find(typeid(T));
        if (it == type_registry_.end()) return obj_ptr<T>();

        auto vec = it->second;
        if (vec.size() == 0) return obj_ptr<T>();

        return make_obj_from_shared<T>(vec[0]); 
    }

    obj_ptr<Object> find_object_from_instance_id(int32_t instance_id) {
        auto it = registry_.find(instance_id);
        if (it == registry_.end()) return obj_ptr<Object>();

        obj_ptr<Object> object = make_obj_from_shared<Object>(it->second.obj);
        return object;
    }

    template <typename T>
    std::vector<obj_ptr<T>> find_objects_by_type() {
        std::vector<obj_ptr<T>> result;
        std::lock_guard<std::mutex> lk(mutex_);

        auto it = type_registry_.find(typeid(T));
        if (it == type_registry_.end()) return result;

        for (auto& sp : it->second) {
            result.emplace_back(make_obj_from_shared<T>(sp));
        }

        return result;
    }

    template <typename T>
    obj_ptr<T> instantiate_obj(const obj_ptr<T>& original) {
        static_assert(std::is_base_of<Object, T>::value, "T must derive from Object");
        std::lock_guard<std::mutex> lk(mutex_);

        auto sp = original.lock();
        if (!sp) return obj_ptr<T>();

        T* raw_copy = new T(*sp);

        int new_id = next_id_++;
        raw_copy->m_instance_id = new_id;

        raw_copy->set_name(generate_clone_name(raw_copy->name()));
        raw_copy->m_destroy_pending = false;
        raw_copy->m_destroy_time = 0.0f;

        std::shared_ptr<T> sp_new(raw_copy, obj_deleter{});

        registry_.emplace(new_id, RegistryEntry(sp_new, typeid(T)));
        type_registry_[typeid(T)].push_back(sp_new);

        return obj_ptr<T>(sp_new);
    }


private:
    obj_registry() : next_id_(0) {}
    ~obj_registry() = default;

    template <typename T>
    static obj_ptr<T> make_obj_from_shared(const std::shared_ptr<Object>& sp) {
        return obj_ptr<T>(std::weak_ptr<T>(std::static_pointer_cast<T>(sp)));
    }

    static std::string generate_clone_name(const std::string& original_name) {
        const std::string clone_suffix = "(Clone)";
        if (original_name.size() >= clone_suffix.size() &&
            original_name.compare(original_name.size() - clone_suffix.size(),
                                  clone_suffix.size(),
                                  clone_suffix) == 0)
        {
            return original_name;
        }

        return original_name + clone_suffix;
    }



    std::unordered_map<int, RegistryEntry> registry_;
    std::unordered_map<std::type_index, std::vector<std::shared_ptr<Object>>> type_registry_;
    std::mutex mutex_;
    std::atomic<int> next_id_;
    std::vector<int32_t> destroy_queue_;
};

template <typename T, typename... Args>
obj_ptr<T> make_obj(Args&&... args) {
    return obj_registry::instance().make_obj<T>(std::forward<Args>(args)...);
}

template <typename T>
obj_ptr<T> deserialize_obj(const std::string& source) {
    return obj_registry::instance().deserialize_obj<T>(source);
}

#endif /* OBJ_PTR_HPP */