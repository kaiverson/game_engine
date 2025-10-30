#ifndef COMPONENT_HPP
#define COMPONENT_HPP

#include "object.hpp"

#include <imgui.h>

class GameObject; // Forward declaration
class Transform;

class Component : public Object {
    SerializeClass(Component, Object);

public:
    Component(obj_ptr<GameObject> game_object, ctor_key key) : m_game_object(game_object), Object("Component", key) {}
    Component(obj_ptr<GameObject> game_object, std::string name, ctor_key key) : m_game_object(game_object), Object(std::move(name), key) {}
    Component(obj_ptr<GameObject> game_object, std::string name, HideFlags hide_flags, ctor_key key) : m_game_object(game_object), Object(std::move(name), hide_flags, key) {}
    virtual ~Component() = default;
    virtual void start() {}
    virtual void update(const float delta_time) {}

    virtual void draw_inspector_ui() {
        ImGui::Text("No UI available for this component.");
    };

    template <typename T>
    obj_ptr<T> get_component() {
        return game_object()->get_component<T>();
    }

    obj_ptr<Component> get_component_at_index(int index) {
        return game_object()->get_component_at_index(index);
    }

    // int get_component_count() { return components_.size(); }

    // template <typename T>
    // obj_ptr<T> get_component_in_children(bool include_inactive = false);

    int get_component_index(obj_ptr<Component> component);

    template <typename T>
    obj_ptr<T> get_component_in_parent(bool include_inactive = false) {
        return get_component_in_parent<T>(include_inactive);
    }

    template <typename T>
    std::vector<obj_ptr<T>> get_components() {
        return game_object()->get_components<T>();
    }

    template <typename T>
    std::vector<obj_ptr<T>> get_components_in_children(bool include_inactive = false) {
        return game_object()->get_components_in_children<T>(include_inactive);
    }

    template <typename T>
    std::vector<obj_ptr<T>> get_components_in_parent(bool include_inactive = false) {
        return game_object()->get_components_in_parent<T>(include_inactive);
    }

    template <typename T>
    bool try_get_component(obj_ptr<T>& out_component) {
        return m_game_object->try_get_component<T>(out_component);
    }


    // ===== Messaging =====
    void broadcast_message(const std::string& method_name/*, object parameter = null, SendMessageOptions options = SendMessageOptions.RequireReceiver*/);

    void send_message(const std::string& method_name/*, object parameter = null, SendMessageOptions options = SendMessageOptions.RequireReceiver*/);
    
    void send_message_upwards(const std::string& method_name/*, object parameter = null, SendMessageOptions options = SendMessageOptions.RequireReceiver*/);


    // ===== Utility
    bool compare_tag(const std::string& tag) {
        m_game_object->compare_tag(tag);
    }


public:
    obj_ptr<GameObject> game_object() const { return m_game_object; }
    const std::string& tag() const { m_game_object->tag(); }
    obj_ptr<Transform> transform() const { m_game_object->transform(); }

protected:
    SerializeField(obj_ptr<GameObject>, m_game_object);

};

#endif // COMPONENT_HPP