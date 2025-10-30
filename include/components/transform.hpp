#ifndef TRANSFORM_COMPONENT_HPP
#define TRANSFORM_COMPONENT_HPP

#include "components/component.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <iostream>

struct TransformParams {
    glm::vec3 position = glm::vec3(0.0f);
    glm::quat rotation = glm::quat(glm::vec3(0.0f));
    glm::vec3 scale = glm::vec3(1.0f);
};

class Transform : public Component {
    SerializeClass(Transform, Component);

private:

public:

    Transform(obj_ptr<GameObject> game_object, ctor_key key) 
      : m_local_rotation(glm::quat(1,0,0,0)),
        m_local_position(0.0f),
        m_local_scale(1.0f),
        m_constrain_proportions_scale(false),
        m_father(),
        m_local_euler_angles_hint(0.0f),
        m_local_to_world_matrix(1.0f),
        m_local_to_world_dirty(true),
        m_world_to_local_dirty(true),
        Component(game_object, key)
    {  }

    
    // void start(obj_ptr<GameObject>& game_object) override {}

    // void update(obj_ptr<GameObject>& game_object, const float delta_time) override {
    //     // Update the transform matrix of the game object
    //     transform_ = glm::translate(glm::mat4(1.0f), position) *
    //                 glm::mat4_cast(rotation) *
    //                 glm::scale(glm::mat4(1.0f), scale);
    // }

    // void print_transform() {
    //     std::cout << "Position = {" << position.x << " " << position.y << " " << position.z << "}\n";
    //     std::cout << "Rotation = {" << rotation.x << " " << rotation.y << " " << rotation.z << " " << rotation.w << "}\n";
    //     std::cout << "\n";      
    // }

    // void draw_inspector_ui() override {
    //     ImGui::Text("Transform");

    //     // Position
    //     float pos[3] = { position.x, position.y, position.z };
    //     if (ImGui::DragFloat3("Position", pos, 0.1f)) {
    //         position = glm::vec3(pos[0], pos[1], pos[2]);
    //     }

    //     // Rotation
    //     static float rot[3] = {
    //         glm::degrees(rotation.x),
    //         glm::degrees(rotation.y),
    //         glm::degrees(rotation.z)
    //     };
    //     if (ImGui::DragFloat3("Rotation", rot, 1.0f, -180.0f, 180.0f)) {
    //         rotation = glm::vec3(
    //             glm::radians(rot[0]),
    //             glm::radians(rot[1]),
    //             glm::radians(rot[2])
    //         );
    //     }

    //     // Scale
    //     float scl[3] = { scale.x, scale.y, scale.z };
    //     if (ImGui::DragFloat3("Scale", scl, 0.1f, 0.01f, 100.0f)) {
    //         scale = glm::vec3(scl[0], scl[1], scl[2]);
    //     }
    // }

    void detach_children() {
        set_children_dirty();
        // TODO: world transform shouldn't change after detatchment. For now it will
        std::cout << "[Transform]: Warning - Transform::detach_children() alters childrens world transform. FIXME!!!!" << "\n";

        for (const auto& child : m_children) {
            child->m_father = obj_ptr<Transform>();
        }

        m_children.clear();

    }


    obj_ptr<Transform> find(const std::string& n) {
        // TODO: add hierarchical path name support
        for (const auto& child : m_children) {
            if (child->game_object()->name() == n) {
                return child;
            }
        }

        return obj_ptr<Transform>();
    }

    inline obj_ptr<Transform> get_child(int index) const noexcept {
        if (index < 0 || index >= m_children.size()) return obj_ptr<Transform>();

        return m_children[index];
    }

    void get_local_position_and_rotation(glm::vec3& out_local_position, glm::quat& out_local_rotation);
    void get_position_and_rotation(glm::vec3& out_position, glm::quat& out_rotation);

    int get_sibling_index() noexcept {
        if (!parent()) return -1;
    }

    glm::vec3 inverse_transform_direction(glm::vec3 direction);
    void inverse_transform_directions(std::vector<glm::vec3>& directions);
    glm::vec3 inverse_transform_point(glm::vec3 position);
    void inverse_transform_points(std::vector<glm::vec3>& positions);
    glm::vec3 inverse_transform_vector(glm::vec3 vector);
    void inverse_transform_vectors(const std::vector<glm::vec3> vectors, std::vector<glm::vec3> transformed_vectors);
    
    bool is_child_of(const obj_ptr<Transform>& parent) const {
        if (!parent) return false;

        obj_ptr<Transform> transform = self<Transform>();
        while (transform) {
            if (transform->get_instance_id() == parent->get_instance_id()) {
                return true;
            }

            transform = transform->parent();
        }

        return false;
    }

    void look_at(obj_ptr<Transform> target);
    void look_at(obj_ptr<Transform> target, glm::vec3 world_up);
    void rotate(glm::vec3 eulers/*, Space relative_to*/);
    void rotate_around(glm::vec3 point, glm::vec3 axis, float angle);

    void set_as_first_sibling() {
        set_sibling_index(0);
    }

    void set_as_last_sibling() {
        set_sibling_index(-1);
    }

    void set_local_position_and_rotation(glm::vec3 local_position, glm::quat local_rotation);
    
    void set_sibling_index(int index) {
        if (!parent()) return;

        auto& siblings = parent()->m_children;
        if (index < -1 || index >= (int)siblings.size()) return;

        auto it = std::find(siblings.begin(), siblings.end(), self<Transform>());
        if (it == siblings.end()) return;

        int self_index = std::distance(siblings.begin(), it);

        if (index == -1) {
            self_index = siblings.size() - 1;
        }

        if (self_index == index) return;

        auto elem = siblings[self_index];

        siblings.erase(siblings.begin() + self_index);

        if (self_index < index) {
            index -= 1;
        }

        siblings.insert(siblings.begin() + index, elem);
    }

    glm::vec3 transform_direction(glm::vec3 direction);
    void transform_directions(std::vector<glm::vec3>& directions);

    glm::vec3 transform_point(const glm::vec3& position) {
        glm::vec3 rotated_scaled = m_local_rotation * (m_local_scale * position);
        if (parent()) {
            return parent()->transform_point(rotated_scaled + m_local_position);
        } else {
            return rotated_scaled + m_local_position;
        }
    }

    void transform_points(std::vector<glm::vec3>& positions);
    glm::vec3 transform_vector(glm::vec3 vector);
    void transform_vectors(const std::vector<glm::vec3>& vectors);
    void translate(glm::vec3 translation);
    // void translate(glm::vec3 translation, Space relative_to = space.self);



public:
    // ===== Setters / Getters =====
    int child_count() const { return m_children.size(); }

    glm::vec3 euler_angles() const;

    void set_euler_angles(glm::vec3 euler_angles);

    glm::vec3 forward() const;

    bool has_changed() const;

    void set_has_changed(bool has_changed);

    int hierarchy_capacity() const; // Useful only when I start deep optimizations.
    int hierarchy_count() const; // Same

    glm::vec3 local_euler_angles() const;

    void set_local_euler_angles(glm::vec3 local_euler_angles);

    glm::vec3 local_position() const { return m_local_position; }

    void set_local_position(glm::vec3 local_position) { m_local_position = local_position; }

    glm::quat local_rotation() const { return m_local_rotation; }

    void set_local_rotation(glm::quat local_rotation) { m_local_rotation = local_rotation; }
   
    glm::vec3 local_scale() const { return m_local_scale; }

    void set_local_scale(glm::vec3 local_scale) { m_local_scale = local_scale; }

    glm::mat4 local_to_world_matrix() const {
        if (!m_local_to_world_dirty) return m_local_to_world_matrix;

        glm::mat4 local_mat = 
            glm::translate(glm::mat4(1.0f), m_local_position) * 
            glm::mat4_cast(m_local_rotation) *
            glm::scale(glm::mat4(1.0f), m_local_scale);

        if (m_father) {
            m_local_to_world_matrix = m_father->local_to_world_matrix() * local_mat;
        } else {
            m_local_to_world_matrix = local_mat;
        }

        m_local_to_world_dirty = false;
        m_world_to_local_dirty = true;
        return m_local_to_world_matrix;
    }

    glm::vec3 lossy_scale() const {
        if (!m_father) return m_local_scale;

        glm::vec3 parent_scale = m_father->lossy_scale();
        return parent_scale * m_local_scale;
    }

    obj_ptr<Transform> parent() const { return m_father; }

    void set_parent(obj_ptr<Transform> parent); //{
    //     if (!parent) return;
    //     // TODO: Figure out how to detatch self as child from currnet parent and do it fast!
    //     // Major bug until

    //     m_father = parent;
    //     parent->m_children.push_back(self<Transform>());
    //     set_children_dirty();
    // }

    void set_parent(obj_ptr<Transform> parent, bool world_position_stays);

    glm::vec3 position() const {
        if (!m_father) return m_local_position;

        glm::vec3 parent_pos = m_father->position();
        glm::quat parent_rot = m_father->rotation();
        glm::vec3 parent_scale = m_father->lossy_scale();

        return parent_pos + parent_rot * (parent_scale * m_local_position);
    }

    void set_position(const glm::vec3& position) {
        if (m_father) {
            glm::quat parent_rot = m_father->rotation();
            glm::vec3 parent_pos = m_father->position();
            glm::vec3 parent_scale = m_father->lossy_scale();

            glm::quat inv_parent_rot = inverse_rotation(parent_rot);
            m_local_position = inv_parent_rot * ((position - parent_pos) / parent_scale);
        } else {
            m_local_position = position;
        }

        set_children_dirty();
    }

    glm::vec3 right() const;

    obj_ptr<Transform> root() const {
        // TODO: cache + dirty flag
        obj_ptr<Transform> transform = self<Transform>();

        obj_ptr<Transform> parent = transform->parent();
        while (parent) {
            transform = parent;
            parent = transform->parent();
        }

        return transform;
    }

    void set_root(obj_ptr<Transform> root);

    glm::quat rotation() const {
        if (!m_father) {
            return glm::normalize(m_local_rotation);
        } else {
            return glm::normalize(m_father->rotation() * m_local_rotation);
        }
    }

    void set_rotation(const glm::quat& rotation) {
        if (m_father) {
            glm::quat parent_rot = m_father->rotation();
            m_local_rotation = inverse_rotation(parent_rot) * rotation;
        } else {
            m_local_rotation = rotation;
        }
        m_local_rotation = glm::normalize(m_local_rotation);
        set_children_dirty();
    }

    glm::vec3 up() const;

    glm::mat4 world_to_local_matrix() const {
        if (!m_world_to_local_dirty) return m_world_to_local_matrix;

        glm::mat4 ltow = local_to_world_matrix();
        m_world_to_local_matrix = glm::inverse(ltow);
        m_world_to_local_dirty = false;
        return m_world_to_local_matrix;
    }

    /* SERIALLIZED MEMBERS */
private:
    SerializeField(glm::quat, m_local_rotation);
    SerializeField(glm::vec3, m_local_position);
    SerializeField(glm::vec3, m_local_scale);
    SerializeField(bool, m_constrain_proportions_scale);
    SerializeField(std::vector<obj_ptr<Transform>>, m_children);
    SerializeField(obj_ptr<Transform>, m_father);
    SerializeField(glm::vec3, m_local_euler_angles_hint);

    /* NON SERIALIZED MEMBERS */
private:
    mutable glm::mat4 m_local_to_world_matrix;
    mutable bool m_local_to_world_dirty;

    mutable glm::mat4 m_world_to_local_matrix;
    mutable bool m_world_to_local_dirty;

private:
    void set_children_dirty() {
        m_local_to_world_dirty = true;
        for (auto& child : m_children) {
            if (auto c = child.lock()) {
                c->set_children_dirty();
            }
        } 
    }

    inline glm::quat inverse_rotation(const glm::quat& q) noexcept {
        return glm::conjugate(q);
    }
};

#endif // TRANSFORM_COMPONENT_HPP