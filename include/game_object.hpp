#pragma once

#include <vector>
#include <memory>
#include <string>
#include <iostream>
#include <typeinfo>

#include <imgui.h>

#include "structs.hpp"
#include "components/component.hpp"
#include "components/transform.hpp"
#include "object.hpp"
#include "game_object_utility.hpp"

enum class PrimitiveType {
    Sphere,
    Capsule,
    Cylinder,
    Cube,
    Plane,
    Quad
};

class GameObject : public Object {
    SerializeClass(GameObject, Object);

private:
    void init_transform_component() {
        auto transform = make_obj<Transform>();
        m_components.push_back(transform);
    }

public:
    // ====== Constructors =====
    GameObject(ctor_key key) : Object("New Game Object", key) {
        init_transform_component();
    }

    GameObject(const std::string& name, ctor_key key) : Object(name, key) {
        init_transform_component();
    }

    GameObject(const std::string& name, const std::vector<obj_ptr<Component>>& components, ctor_key key) : Object(name, key), m_components(components) {
        // TODO: make CERTAIN that the first component of components is the transform.
        init_transform_component();
    }

    // ===== Component Management =====
    bool add_component(obj_ptr<Component>& component) {
        if (dynamic_obj_cast<TransformComponent>(component)) {
            std::cerr << "Error: Cannot add a TransformComponent to GameObject " << name <<". It already has one by default.\n";
            return false;
        }

        m_components.push_back(component);
        return true;
    }

    template <typename T>
    obj_ptr<T> get_component() {
        for (auto& component : components_) {
            if (auto casted = std::dynamic_pointer_cast<T>(component)) {
                return casted;
            }
        }

        return obj_ptr<T>();
    }

    obj_ptr<Component> get_component_at_index(int index) { return m_components[index]; }

    int get_component_count() { return m_components.size(); }

    template <typename T>
    obj_ptr<T> get_component_in_children(bool include_inactive = false) {
        if (!include_inactive && !this->active_self()) {
            return obj_ptr<T>();
        }

        obj_ptr<T> component = get_component<T>();
        if (!component.expired()) {
            return component;
        }

        int child_count = transform()->child_count();
        for (int i = 0; i < child_count; i++) {
            component = transform()->get_child(i)->game_object()->get_component_in_children(include_inactive);
            if (!component.expired()) {
                return component;
            }
        }

        return obj_ptr<T>(); // Not found
    }

    int get_component_index(obj_ptr<Component> component) {
        int i = 0;
        for (auto& c : m_components) {
            i++;
            if (c == component) return i;
        }
        return -1;
    }

    template <typename T>
    obj_ptr<T> get_component_in_parent(bool include_inactive = false) {
        if (!include_inactive && !this->active_self()) {
            return obj_ptr<T>();
        }

        obj_ptr<T> component = get_component<T>();
        if (!component.expired()) {
            return component;
        }

        component = transform()->parent()->game_object()->get_component_in_parent<T>();
        if (!component.expired()) {
            return component;
        }

        return obj_ptr<T>();
    }

    template <typename T>
    std::vector<obj_ptr<T>> get_components() {
        std::vector<obj_ptr<T>> result;

        for (auto& c : m_components) {
            auto down_cast = dynamic_obj_cast<T>(c);
            if (!down_cast.expired()) {
                result.push_back(down_cast); 
            }
        }

        return result;
    }

    template <typename T>
    std::vector<obj_ptr<T>> get_components_in_children(bool include_inactive = false) {
        std::vector<obj_ptr<T>> result;

        if (!include_inactive && !this->active_self()) {
            return result;
        }

        obj_ptr<T> component = get_component<T>();
        if (!component.expired()) {
            result.push_back(component);
        }

        int child_count = transform()->child_count();
        for (int i = 0; i < child_count; ++i) {
            std::vector<obj_ptr<T>> components = transform()->get_child(i)->game_object()->get_components_in_children(include_inactive);
            result.insert(result.end(), components.begin(), components.end());
        }

        return result;
    }

    template <typename T>
    std::vector<obj_ptr<T>> get_components_in_parent(bool include_inactive = false) {
        std::vector<obj_ptr<T>> result;

        if (!include_inactive && !this->active_self()) {
            return result;
        }

        obj_ptr<T> component = get_component<T>();
        if (!component.expired()) {
            result.push_back(component);
        }

        std::vector<obj_ptr<T>> components = transform()->parent()->game_object()->get_components_in_parent<T>(include_inactive);
        result.insert(result.end(), components.begin(), components.end());

        return result;
    }

    template <typename T>
    bool try_get_component(obj_ptr<T> out_component) {
        for (auto& c : m_components) {
            auto down_cast = dynamic_obj_cast<T>(c);
            if (!down_cast.expired()) {
                out_component = down_cast;
                return true;
            }
        }

        out_component = obj_ptr<T>();
        return false;
    }


    // ===== Messaging =====
    void broadcast_message(const std::string& method_name/*, object parameter = null, SendMessageOptions options = SendMessageOptions.RequireReceiver*/);

    void send_message(const std::string& method_name/*, object parameter = null, SendMessageOptions options = SendMessageOptions.RequireReceiver*/);
    
    void send_message_upwards(const std::string& method_name/*, object parameter = null, SendMessageOptions options = SendMessageOptions.RequireReceiver*/);


    // ===== Utility
    bool compare_tag(const std::string& tag) const {
        return tag == m_tag_string;
    }

    void set_active(bool value) {
        m_is_active = value;
    } 
    


    // ===== Static Methods =====
    static obj_ptr<GameObject> create_primitive(PrimitiveType type); //{
    //     obj_ptr<GameObject> game_object = make_obj<GameObject>();

    //     game_object->add_component<MeshFilter>();
    //     game_object->add_component<MeshRenderer>();

    //     switch(type) {
    //         case PrimitiveType::Sphere:
    //             game_object->set_name("Sphere");
    //             game_object->add_component<SphereCollider>();
    //             break;

    //         case PrimitiveType::Capsule:
    //             game_object->set_name("Sphere");
    //             game_object->add_component<SphereCollider>();
    //             break;

    //         case PrimitiveType::Cylinder:
    //             game_object->set_name("Sphere");
    //             game_object->add_component<SphereCollider>();
    //             break;

    //         case PrimitiveType::Cube:
    //             game_object->set_name("Sphere");
    //             game_object->add_component<SphereCollider>();
    //             break;

    //         case PrimitiveType::Plane:
    //             game_object->set_name("Sphere");
    //             game_object->add_component<SphereCollider>();
    //             break;

    //         case PrimitiveType::Quad:
    //             game_object->set_name("Sphere");
    //             game_object->add_component<SphereCollider>();
    //             break;
    //     }
    //}

    static obj_ptr<GameObject> find(const std::string& name) {
        // TODO: should use file paths
        auto game_objects = find_objects_by_type<GameObject>();
        for (const auto& game_object : game_objects) {
            if (game_object->is_active() || game_object->name() != name) continue;

            return game_object;
        }

        return obj_ptr<GameObject>();
    }

    static std::vector<obj_ptr<GameObject>> find_game_objects_with_tag(const std::string& tag) {
        std::vector<obj_ptr<GameObject>> result;
        auto game_objects = find_objects_by_type<GameObject>();

        for (const auto& game_object : game_objects) {
            if (game_object->is_active() && game_object->tag() == tag) {
                result.push_back(game_object);
            }
        }

        return result;
    }

    static obj_ptr<GameObject> find_with_tag(const std::string& tag) {
        auto game_objects = find_objects_by_type<GameObject>();

        for (const auto& game_object : game_objects) {
            if (game_object->is_active() && game_object->tag() == tag) {
                return game_object;
            }
        }

        return obj_ptr<GameObject>();
    }

    // Retrieves the Scene which contains the GameObject with the specified instance ID.
    static obj_ptr<Scene> get_scene(int instance_id); 

    static void instantiate_game_objects(
        int source_instance_id, 
        int count, 
        const std::vector<int>& new_instance_ids, 
        const std::vector<int>& new_transform_instance_ids, 
        obj_ptr<Scene>& destination_scene
    );

    static void set_game_objects_active(const std::vector<int>& instance_ids, bool active) {
        for (const auto instance_id : instance_ids) {
            obj_ptr<Object> obj = find_object_from_instance_id(instance_id);
            if (obj.expired()) continue; // TODO: log someday

            obj_ptr<GameObject> go = dynamic_obj_cast<GameObject>(obj);
            if (go.expired()) continue;

            go->set_active(active);
        }
    }



    // ===== Start and Update =====
    void start() {
        for (auto &component : m_components) {          
            component->start();
        }
    }

    void update(const float delta_time) {
        for (auto &component : m_components) {
            component->update(delta_time);
        }
    }

    void draw_inspector_ui() {
        for (const auto& component : m_components) {
            component->draw_inspector_ui();
            ImGui::Separator();
        }
    }

public:
    // ===== Getters / Setters =====
    bool active_in_hierarchy() const {
        auto parent = transform()->parent(); 
        if (parent.expired()) {
            return is_active();
        }

        return parent->game_object()->active_in_hierarchy();
    }
    bool active_self() const { return m_is_active; }
    bool is_static() const { return m_static_editor_flags != StaticEditorFlags::Nothing; }
    void set_is_static(bool is_static) { m_static_editor_flags = is_static ? StaticEditorFlags::Everything : StaticEditorFlags::Nothing; }
    int layer() const { return m_layer; }
    void set_layer(int layer) { m_layer = layer; }
//  obj_ptr<Scene> scene() const { return m_scene; } 
//  void set_scene(obj_ptr<Scene> scene) {} // Don't do this one yet, i'm sure there's lots of extra steps here.
//  SceneCullingMask scene_culling_mask() { return m_scene_culling_mask; }
    std::string tag() const { return m_tag_string; }
    void set_tag(const std::string& tag) { m_tag_string = tag; }
    obj_ptr<Transform> transform() const { return dynamic_obj_cast<Transform>(m_components[0]); }

private:
    SerializeField(std::vector<obj_ptr<Component>>, m_components);
    SerializeField(int, m_layer);
    SerializeField(std::string, m_tag_string);
 // SerializeField(m_icon)
    SerializeField(int, m_nav_mesh_layer);
    SerializeField(StaticEditorFlags, m_static_editor_flags); // = StaticEditorFlags::Nothing
    SerializeField(bool, m_is_active); // = true




};