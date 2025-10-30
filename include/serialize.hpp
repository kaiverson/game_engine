#pragma once 

#include "obj_ptr.hpp"

#include <iostream>
#include <concepts>
#include <string>
#include <vector>
#include <unordered_map>
#include <functional>
#include <typeindex>
#include <typeinfo>
#include <utility>
#include <mutex>
#include <optional>

enum class FieldOptions : unsigned {
    None = 0,
    Serializable = 1 << 0,
    ReadOnly = 1 << 1,
};

inline FieldOptions operator|(FieldOptions a, FieldOptions b) {
    return static_cast<FieldOptions>(static_cast<unsigned>(a) | static_cast<unsigned>(b));
}
inline FieldOptions operator|=(FieldOptions& a, FieldOptions b) {
    a = a | b; return a;
}
inline bool has_options(FieldOptions opts, FieldOptions test) {
    return (static_cast<unsigned>(opts) & static_cast<unsigned>(test)) != 0;
}

struct FieldInfo {
    std::string name;
    std::type_index type = typeid(void);
    FieldOptions options = FieldOptions::None;

    std::function<void(void* object_ptr, std::ostream& os)> serializer;
};

struct TypeInfo {
    std::string name;
    std::optional<std::type_index> base;
    std::vector<FieldInfo> fields;
};

inline std::unordered_map<std::type_index, TypeInfo>& get_type_registry() {
    static std::unordered_map<std::type_index, TypeInfo> registry;
    return registry;
}

inline std::mutex& get_type_registry_mutex() {
    static std::mutex m;
    return m;
}

template <typename T, typename Base = void>
struct TypeRegistrar {
    static bool register_type() {
        std::lock_guard<std::mutex> lock(get_type_registry_mutex());
        auto& reg = get_type_registry();

        std::type_index ti(typeid(T));
        auto& info = reg[ti];
        info.name = typeid(T).name();

        if constexpr (!std::is_same_v<Base, void>)
            info.base = std::type_index(typeid(Base));

        return true;
    }

    inline static const bool registered = register_type();
};

inline std::vector<FieldInfo> get_all_fields(std::type_index t) {
    std::vector<FieldInfo> out;
    auto& registry = get_type_registry();
    std::unordered_map<std::type_index, bool> visited;
    std::type_index current = t;

    std::vector<std::type_index> chain;
    while (true) {
        auto it = registry.find(current);
        if (it == registry.end()) break;

        chain.push_back(current);
        if (!it->second.base.has_value()) break;

        current = *it->second.base;
        if (visited[current]) break;

        visited[current] = true;
    }

    for (auto it = chain.rbegin(); it != chain.rend(); ++it) {
        const auto &ti = registry[*it];
        out.insert(out.end(), ti.fields.begin(), ti.fields.end());
    }
    return out;
}


inline std::string beautify_type_name(const std::string& raw) {
    int i = 0;
    while (i < raw.size() && std::isdigit(raw[i])) ++i;
    return raw.substr(i);
}

template <typename T>
inline void serialize_object(const obj_ptr<T>& obj, std::ostream& os) {
    if (!obj) {
        os << "null" << "\n";
        return;
    }

    std::type_index type = typeid(T);
    auto fields = get_all_fields(type);

    os << "--- !u!" << 1 << " &" << obj.lock().get() << "\n";
    os << beautify_type_name(type.name()) << ":" << "\n";
    for (const auto& f : fields) {
        if (!has_options(f.options, FieldOptions::Serializable)) continue;
        os << "  " << f.name << ": ";
        f.serializer(obj.lock().get(), os);
        os << "\n";
    }
}

// Concept to check if type T is stream-printable
template <typename T>
concept StreamPrintable = requires(std::ostream& os, const T& value) {
    { os << value } -> std::same_as<std::ostream&>;
};

// Value is only true if T is in an obj_ptr
template <typename T>
struct is_obj_ptr : std::false_type {};
template <typename T>
struct is_obj_ptr<obj_ptr<T>> : std::true_type {};

template <typename T>
void serialize_field_value(std::ostream& os, const T& value) {
    if constexpr (is_obj_ptr<T>::value) {
        auto ptr = value.lock();
        if (!ptr) {
            os << "{file_id: 0}";
            return;
        }

        os << "{file_id: " << ptr.get() << "}";
    } else if constexpr (StreamPrintable<T>) {
        os << value;
    } else {
        os << "#";
    }
}




#define CONCAT_IMPL(a, b) a##b
#define CONCAT(a, b) CONCAT_IMPL(a, b)

#define SerializeClassBase(BASE) \
    using ThisClass = BASE; \
    inline static const bool __type_reg__ = TypeRegistrar<BASE>::registered

#define SerializeClass(DERIVED, BASE) \
    using ThisClass = DERIVED; \
    inline static const bool __type_reg__ = TypeRegistrar<DERIVED, BASE>::registered

// default options: Serializable
#define SerializeField(TYPE, NAME) SerializeFieldOpt(TYPE, NAME, FieldOptions::Serializable)

#define SerializeFieldOpt(TYPE, NAME, OPTIONS)                                 \
    TYPE NAME;                                                                 \
    inline static void CONCAT(register_field_, NAME)() {                       \
        FieldInfo f;                                                           \
        f.name = #NAME;                                                        \
        f.type = std::type_index(typeid(TYPE));                                \
        f.options = OPTIONS;                                                   \
        auto memptr = &ThisClass::NAME;                                        \
        f.serializer = [memptr](void* object_ptr, std::ostream& os) {          \
            auto obj = reinterpret_cast<ThisClass*>(object_ptr);               \
            serialize_field_value(os, obj->*memptr);                           \
        };                                                                     \
        get_type_registry()[std::type_index(typeid(ThisClass))].fields.push_back(std::move(f)); \
    }                                                                          \
    inline static const bool CONCAT(NAME, _registered_) = [](){                \
        std::lock_guard<std::mutex> lock(get_type_registry_mutex());           \
        CONCAT(register_field_, NAME)();                                       \
        return true;                                                           \
    }();
