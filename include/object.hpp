#ifndef OBJECT_HPP_
#define OBJECT_HPP_

#include "obj_ptr.hpp"
#include "serialize.hpp"

#include <algorithm>
#include <atomic>
#include <iostream>
#include <string>
#include <sstream>
#include <memory>
#include <mutex>
#include <typeindex>
#include <vector>
#include <unordered_map>
#include <future>


class AsyncInstantiateOperationBase;
class GameObject;
class TransformComponent;

/**
 * @brief Base class for all objects the game engine can reference.
 */
class Object {
    SerializeClassBase(Object);

public:
    enum class FindObjectsInactive { Exclude, Include };
    enum class FindObjectsSortMode { None, InstanceID };
    enum class HideFlags {
        None = 0, 
        HideInHierarchy = 1 << 0, 
        HideInInspector = 1 << 1,
        DontSaveInEditor = 1 << 2, 
        NotEditable = 1 << 3, 
        DontUnloadUnusedAsset = 1 << 4,
        DontSave = 1 << 5, 
        HideAndDontSave = 1 << 6
    };

    // ===== Disable Constructors =====
    // Object(const Object& other) = delete;
    // Object& operator=(const Object&) = delete;
    // Object(Object&&) = delete;
    // Object& operator=(Object&&) = delete;
    
protected:
    // ===== Constructors / Desructors =====
    Object(const std::string& name, HideFlags hide_flags, ctor_key key);
    Object(const std::string& name, ctor_key key);
    virtual ~Object();

private:
    friend class obj_registry;
    friend struct obj_deleter;
    
public:
    // ===== Instance Management =====
    int32_t get_instance_id() const { return m_instance_id; }
    std::string to_string() const { return m_name; };

    // ===== Static Management Methods =====
    template <typename T>
    static void destroy(obj_ptr<T> object, float t = 0.0f) {
        static_assert(std::is_base_of_v<Object, T>, "T must derive from Object");

        if (auto sp = object.lock()) {
            sp->m_destroy_pending = true;
            sp->m_destroy_time = t;
            obj_registry::instance().queue_destroy(object);
        }
    }

    template <typename T>
    static void destroy_immediate(obj_ptr<T> object) {
        static_assert(std::is_base_of_v<Object, T>, "T must derive from Object");

        if (auto sp = object.lock()) {
            sp->m_destroy_pending = true;
            obj_registry::instance().destroy_obj(object);
        }
    }

    static void dont_destroy_on_load(obj_ptr<Object> target);

    // ===== Object Finding Methods =====
    template <typename T>
    static obj_ptr<T> find_any_object_by_type(FindObjectsInactive find_inactive = FindObjectsInactive::Exclude) {
        return obj_registry::instance().find_any_object_by_type<T>();
    }

    template <typename T>
    static obj_ptr<T> find_first_object_by_type(FindObjectsInactive find_inactive = FindObjectsInactive::Exclude) {
        return obj_registry::instance().find_first_object_by_type<T>();
    }
    
    static obj_ptr<Object> find_object_from_instance_id(int32_t instance_id) {
        auto object = obj_registry::instance().find_object_from_instance_id(instance_id);
        return object;
    }

    template <typename T>
    static std::vector<obj_ptr<T>> find_objects_by_type(
        FindObjectsInactive find_inactive = FindObjectsInactive::Exclude,
        FindObjectsSortMode sort_mode = FindObjectsSortMode::None) 
    {
        return obj_registry::instance().find_objects_by_type<T>();
    }

    // ===== Instantiation Methods =====
    template <typename T>
    static obj_ptr<T> instantiate(const obj_ptr<T>& original) {
        return obj_registry::instance().instantiate_obj<T>(original);
    }
    
    static obj_ptr<GameObject> instantiate(const obj_ptr<GameObject>& original, const TransformComponent& parent);

    // ===== Async Instantiation =====
    template <typename T>
    static std::future<obj_ptr<T>> instantiate_async(obj_ptr<T> original);

    // ===== Extra methods for testing =====
    static void reset(bool keep_persistent = false);
    bool is_active() const { return !m_destroy_pending; }

    // static void print_stuff() {
    //     obj_registry::instance().debug_print();
    // }

    // ===== Operators ======
    explicit operator bool() const {
        return is_active();
    }

    inline bool operator==(const Object& rhs) {
        bool lhs_valid = is_active();
        bool rhs_valid = rhs.is_active();

        if (!lhs_valid && !rhs_valid) return true;
        if (!lhs_valid || !rhs_valid) return false;

        return get_instance_id() == rhs.get_instance_id();
    }

    inline bool operator!=(const Object& rhs) {
        return !(*this == rhs);
    }

protected:
    template <typename T>
    obj_ptr<T> self() const {
        return dynamic_obj_cast<T>(
            find_object_from_instance_id(get_instance_id())
        );
    }

protected:
    SerializeField(HideFlags, m_object_hide_flags);
//  SERIALIZE_FIELD(SourceObject, m_corresponding_source_object);
//  SERIALIZE_FIELD(Prefab, m_prefab_instance);
//  SERIALIZE_FIELD(Prefab, m_prefab_asset);
    SerializeField(std::string, m_name);

public:
    /* Properties */
    std::string name() const { return m_name; }
    void set_name(const std::string& name) { m_name = name; }

private:
    int32_t m_instance_id;
    bool m_destroy_pending = false;
    float m_destroy_time = 0.0f;
    
};

inline std::ostream& operator<<(std::ostream& os, const Object& obj) {
    return os << obj.name();
}


#endif /* OBJECT_HPP_ */