#ifndef RENDER_MESH_COMPONENT_HPP
#define RENDER_MESH_COMPONENT_HPP

#include "component.hpp"
#include "mesh.hpp"
#include "material.hpp"

#include <glad/glad.h>
#include <vector>
#include <glm/glm.hpp>
#include <limits>
#include <cassert>

class RenderMeshComponent : public Component {
private: 
    obj_ptr<Mesh> mesh;
    std::vector<obj_ptr<Material>> materials;
    std::shared_ptr<TransformComponent> transform_component;
    glm::mat4 cached_transform;

public:
    explicit RenderMeshComponent(obj_ptr<Mesh> mesh, ctor_key key) : Component("Render Mesh Component", key) {
        set_mesh(mesh);

        BoundingBox bb = mesh->get_bounding_box();
        glm::vec3 c = bb.get_center();

        std::cout << "Render Mesh Component: " << c.x << " " << c.y << " " << c.z << "\n";
    }

    void set_mesh(obj_ptr<Mesh> mesh) {
        this->mesh = mesh;
        materials.resize(mesh ? mesh->get_submesh_count() : 0, nullptr);
    }
    
    bool set_material(size_t submesh_index, obj_ptr<Material> material) {        
        if (submesh_index >= materials.size()) {
            std::cerr << "submesh index out of range\n";
            return false;
        }
        
        materials[submesh_index] = material;
        return true;
    }

    bool render(const glm::mat4& projection, const glm::mat4& view, const glm::vec3& camera_position, const LightProperties& light_properties) {
        if (!mesh || !transform_component) return false;

        glm::mat4 current_transform = transform_component->get_transform();
            
        // if (current_transform != cached_transform) {
            for (auto &material : materials) {
                if (material) material->set_matrix("transform", current_transform);
            }
            // cached_transform = current_transform;
        // }

        for (auto &material : materials) {
            material->set_matrix("projection", projection);
            material->set_matrix("view", view);

            material->set_vector("light.ambient", light_properties.ambient);
            material->set_vector("light.diffuse", light_properties.diffuse);
            material->set_vector("light.direction", light_properties.direction);
        }

        bool success;
        mesh->upload_to_GPU();
        success = mesh->bind();
        if (!success) std::cout << "rmc: Mesh not bound!!!\n";
        for (size_t i = 0; i < mesh->get_submesh_count(); ++i) {
            if (i < materials.size() && materials[i]) {
                materials[i]->apply();
                success = mesh->draw_submesh(i);
                if (!success) std::cout << "Submesh " << i << " not drawn\n";
            }
        }
        return true;
    }

    std::vector<std::shared_ptr<Material>> get_materials() const { return materials; }

    void start(GameObject &game_object) override {
        transform_component = game_object.get_component<TransformComponent>();

        assert(transform_component && "GameObject lacks TransformComponent");
    }

    void draw_inspector_ui() override {
        ImGui::Text("Render Mesh");

        if (mesh) {
            ImGui::Text("Mesh: %s", mesh->get_name().c_str());
        } else {
            ImGui::Text("Mesh: None");
        }

        size_t i = 0;
        for (const auto& material : materials) {
            if (material) {
                ImGui::Separator();
                ImGui::Text("Material %zu", i);

                // material->draw_uniforms_gui();
            } else {
                ImGui::Text("Material %zu: None", i);
            }
            i++;
        }
    }
};

#endif // RENDER_MESH_COMPONENT_HPP