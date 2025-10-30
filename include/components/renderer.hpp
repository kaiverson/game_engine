#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "material.hpp"
#include "components/component.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

class Renderer : public Component {
    SerializeClass(Renderer, Component);

public:
    Renderer(obj_ptr<GameObject> game_object, ctor_key key) : Component(game_object, key) {}

public:
    // void get_closest_reflection_probes(const std::vector<ReflectionProbeBlenInfo>& result);
    void get_materials(std::vector<Material>& m) const;
    // void get_property_block(MaterialPropertyBlock properties);
    // void get_property_block(MaterialPropertyBlock properties, int material index);
    void get_shared_material(std::vector<Material>& m) const;
    bool has_property_block() const;
    void reset_bounds();
    void reset_local_bounds();
    void set_material(const std::vector<obj_ptr<Material>>& materials);
    // void set_property_block(MaterialPropertyBlock properties);
    // void set_property_block(MaterialPropertyBlock properties, int material_index);
    void set_shared_material(const std::vector<obj_ptr<Material>>& materials);

public:
    bool allow_occlusion_when_dynamic();
    void set_allow_occlusion_when_dynamic(bool allow_occlusion_when_dynamic); 
    // Bounds bounds();
    // void set_bounds(Bounds bounds);
    bool enabled();
    void set_enabled(bool enabled);
    bool force_rendering_off();
    void set_force_rendering_off(bool force_rendering_off);
    bool is_LOD0();
    void set_is_LOD0(bool is_LOD0);
    bool is_part_of_static_batch();
    void set_is_part_of_static_batch(bool is_part_of_static_batch);
    bool is_visible();
    int lightmap_index();
    void set_lightmap_index(int lightmap_index);
    glm::vec4 lightmap_scale_offset();
    void set_lightmap_scale_offset(glm::vec4 lightmap_scale_offset);
    obj_ptr<GameObject> light_probe_proxy_volume_override();
    void set_light_probe_proxy_volume_override(obj_ptr<GameObject> light_probe_proxy_volume_override);
    // Rendering.LightProbeUsage light_probe_usage();
    // void set_light_probe_usage(Rendering.LightProbeUsage light_probe_usage());
    // Bounds local_bounds();
    // void set_local_bounds(Bounds local_bounds);
    glm::mat4 local_to_world_matrix();
    // LODGroup LOD_group();
    // void set_LOD_group(LODGroup LOD_group);
    obj_ptr<Material> material();
    void set_material(obj_ptr<Material> material);
    std::vector<obj_ptr<Material>> materials();
    void set_materials(std::vector<obj_ptr<Material>> materials);
    // MotionVectorGenerationMode motion_vector_generation_mode();
    // void set_motion_vector_generation_mode(MotionVectorGenerationMode motion_vector_generation_mode);
    obj_ptr<Transform> probe_anchor();
    void set_probe_anchor(obj_ptr<Transform> probe_anchor);
    // Rendering.RayTracingAccelerationStructureBuildFlags ray_tracing_acceleration_structure_build_flags();
    // void set_ray_tracing_acceleration_structure_build_flags(Rendering.RayTracingAccelerationStructureBuildFlags ray_tracing_acceleration_structure_build_flags);
    // bool ray_tracing_acceleration_structure_build_flags();
    // void set_ray_tracing_acceleration_structure_build_flags(bool ray_tracing_acceleration_structure_build_flags_override);
    // Experimental.Rendering.RayTracingMode ray_tracing_mode();
    // void set_ray_tracing_mode(Experimental.Rendering.RayTracingMode ray_tracing_mode);
    int realtime_lightmap_index();
    void set_realtime_lightmap_index(int realtime_lightmap_index);
    glm::vec4 realtime_lightmap_scale_offset();
    void set_realtime_lightmap_scale_offset(glm::vec4 realtime_lightmap_scale_offset);
    bool receive_shadows();
    void set_receive_shadows(bool receive_shadows);
    // Rendering.ReflectionProbeUsage reflection_probe_usage();
    // void set_reflection_probe_usage(Rendering.ReflectionProbeUsage reflection_probe_usage);
    int renderer_priority();
    void set_renderer_priority(int renderer_priority);
    uint32_t rendering_layer_mask();
    void set_rendering_layer_mask(uint32_t rendering_layer_mask);
    // Rendering.ShadowCastingMode shadow_casting_mode();
    // void set_shadow_casting_mode(Rendering.ShadowCastingMode shadow_casting_mode);
    obj_ptr<Material> shared_material();
    void set_shared_material(obj_ptr<Material> shared_material);
    std::vector<obj_ptr<Material>> shared_materials();
    void set_shared_materials(std::vector<obj_ptr<Material>> shared_materials);
    int sorting_layer_id();
    void set_sorting_layer_id(int sorting_layer_id);
    std::string sorting_layer_name();
    void set_sorting_layer_name(std::string sorting_layer_name);
    int sorting_order();
    void set_sorting_order(int sorting_order);
    bool static_shadow_caster();
    void set_static_caster(bool static_shadow_caster);
    glm::mat4 world_to_local_matrix();

protected:

};

#endif /* RENDERER_HPP */