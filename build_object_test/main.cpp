#include "object.hpp"
#include "obj_ptr.hpp"

#include <iostream>

class GameObject : public Object {public: GameObject(std::string name, ctor_key k) : Object(name, k) {}};
class Component : public Object {
    SerializeClass(Component, Object);
    public: Component(std::string name, ctor_key k) : Object(name, k), m_hi(81), m_go(10461046) {}
    SerializeField(obj_ptr<GameObject>, m_game_object);
    protected:
    SerializeField(int, m_hi);
    SerializeField(long long, m_go);
};
class Behavior : public Component {public: Behavior(std::string name, ctor_key k) : Component(name, k) {}};
class MonoBehavior : public Behavior {public: MonoBehavior(std::string name, ctor_key k) : Behavior(name, k) {}};

class Ind {};

template <typename T>
void print_all_names() {
    std::cout << "All objects of type " << typeid(T).name() << ":\n";
    for (const auto& obj : Object::find_objects_by_type<T>()) {
        std::cout << " - " << obj->name() << "\n";
    }
    std::cout << "\n";
}

int main() {
    // ===== Create objects =====
    auto o1 = make_obj<Object>("O1");
    auto g1 = make_obj<GameObject>("G1");
    auto c1 = make_obj<Component>("C1");
    auto c2 = make_obj<Component>("C2");
    auto c3 = MonoBehavior::instantiate(c2);
    auto c4 = MonoBehavior::instantiate(c3);
    auto b1 = make_obj<Behavior>("B1");
    auto m1 = make_obj<MonoBehavior>("M1");
    auto m2 = MonoBehavior::instantiate(m1);
    auto m3 = MonoBehavior::instantiate(m2);
    auto m4 = MonoBehavior::instantiate(m3);

    // ===== Access members =====
    std::cout << c1 << " " << c2 << "\n";

    // ===== Lock, dereference, test operator* =====
    if (o1) {
        std::cout << "o1 locked: " << (*o1).name() << "\n";
    }

    // ===== Print all objects by type =====
    print_all_names<Object>();
    print_all_names<Component>();
    print_all_names<Behavior>();
    print_all_names<MonoBehavior>();

    // ===== Destroy an object and test expiration =====
    Object::destroy_immediate(c1);
    std::cout << "After destroying c1:\n";
    print_all_names<Object>();
    print_all_names<Component>();
    print_all_names<Behavior>();
    print_all_names<MonoBehavior>();

    // ===== Test expired obj_ptr =====
    try {
        std::cout << c1->name() << "\n"; // should throw
    } catch (const std::runtime_error& e) {
        std::cout << "Caught expected exception: " << e.what() << "\n";
    }
    std::cout << "C1 to string: " << c1 << "\n\n";

    std::cout << "Random Components: ";
    for (int i = 0; i < 8; i++) {
        std::cout << Object::find_any_object_by_type<Component>() << " ";
    }
    std::cout << "\n\n";

    std::cout << "First MonoBehavior: " << MonoBehavior::find_first_object_by_type<MonoBehavior>() << "\n\n";

    // ===== Attempt invalid creation (should fail at compile time) =====
    // auto i1 = make_obj<Ind>("I1"); // should fail static_assert

    // Object::print_stuff();

    std::cout << "Is M1 == M2???: " << (m1==m2 ? "true" : "false") << "\n";
    std::cout << "Is C1 == C1???: " << (c1==c1 ? "true" : "false") << "\n";

    std::cout << "\n\nBefore destroy: " << m2 << "\n";
    Object::destroy(m2);
    std::cout << "After destroy: " << m2 << "\n";
    obj_registry::instance().process_destroy_queue();
    std::cout << "After frame: " << m2 << "\n";

    std::cout << "\n";
    // List of all the classes and their serializable fields
    auto& registry = get_type_registry();
    for (auto &[a, b] : registry) {
        std::cout << b.name << "\n";
        if (b.base.has_value()) {
            for (auto c : registry[b.base.value()].fields) {
                std::cout << "  ";
                std::cout << c.name << ": \n";
                // c.serializer((void*)0, std::cout);
            } 
        }
        for (auto c : b.fields) {
            std::cout << "  ";
            std::cout << c.name << ": \n";
            // c.serializer((void*)0, std::cout);
        }
    }
    std::cout << "\n\n";

    c2->m_game_object = make_obj<GameObject>("hi");

    std::cout << "%YAML 1.1" << "\n";
    std::cout << "%TAG !u! tag:game_engine,2025:" << "\n";
    serialize_object(c2, std::cout);
    serialize_object(o1, std::cout);

    return 0;
}