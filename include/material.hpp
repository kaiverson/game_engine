#ifndef MATERIAL_HPP
#define MATERIAL_HPP

#include "color.hpp"
#include "shader.hpp"
#include "shader_variant.hpp"
#include "texture.hpp"
#include "material_property.hpp"
#include "object.hpp"


#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <imgui.h>

#include <iostream>
#include <memory>
#include <unordered_map>
#include <variant>
#include <string>


/** 
 * @class Material
 * @brief Represents a material in the game engine, managing shaders, textures, and properties.abort
 * 
 * The Matrial class encapsulates shader programs, textures, and uniform properties
 * to define the appearanceof objects in the scene. It provides methods to set properties,
 * bind the material for rendering, and reload shaders dynamically.
 */
class Material : public Object {

public:

    /**
     * Constructor.
     */
    Material(std::string name, ctor_key key);

    /**
     * Destructor.
     */
    ~Material();

    /**
     * APPLY
     */
    public: void apply() const;


    /**
     * BUFFER
     */
    void get_buffer(const std::string& name); // create/return a GraphicsBufferHandle, also figure out what that is.
    bool has_buffer(const std::string& name);
    bool has_buffer(int name_id);
    void set_buffer(const std::string& name, float f); // ADD ComputeBuffer
    void set_buffer(int name_id, float f);
    void set_buffer(const std::string& name, int i); // ADD GraphicsBuffer
    void set_buffer(int name_id, int i);
    
    /**
     * COLOR
     */
    Color get_color(const std::string& name);
    Color get_color(int name_id);
    bool has_color(const std::string& name);
    bool has_color(int name_id);
    void set_color(const std::string& name, Color value); 
    void set_color(int name_id, Color value);

    /**
     * COLOR ARRAY
     */
    std::vector<Color> get_color_array(const std::string& name); 
    std::vector<Color> get_color_array(int name_id);
    void set_color_array(const std::string& name, std::vector<Color> value); 
    void set_color_array(int name_id, std::vector<Color> value); 

    /**
     * CONSTANT BUFFER
     */
    void get_constant_buffer(const std::string& name); // return Graphics Buffer Handle
    bool has_constant_buffer(const std::string& name);
    bool has_constant_buffer(int name_id);
    void set_constant_buffer(); // Come back to this with Compute/Graphics buffers

    /**
     * FLOAT
     */
    float get_float(const std::string& name);
    float get_float(int name_id);
    bool has_float(const std::string& name);
    bool has_float(int name_id);
    void set_float(const std::string& name, float value);
    void set_float(int name_id, float value);

    /**
     * FLOAT ARRAY
     */
    std::vector<float> get_float_array(const std::string& name);
    std::vector<float> get_float_array(int name_id);
    void set_float_array(const std::string& name, std::vector<float> values);
    void set_float_array(int name_id, std::vector<float> values);

    /**
     * INTEGER
     */
    int get_integer(const std::string& name);
    int get_integer(int name_id);
    bool has_integer(const std::string& name);
    bool has_integer(int name_id);
    void set_integer(const std::string& name, int value);
    void set_integer(int name_id, int value);

    /**
     * MATRIX
     */
    glm::mat4 get_matrix(const std::string& name);
    glm::mat4 get_matrix(int name_id);
    bool has_matrix(const std::string& name);
    bool has_matrix(int name_id);
    void set_matrix(const std::string& name, glm::mat4 value);
    void set_matrix(int name_id, glm::mat4 value);

    /**
     * MATRIX ARRAY
     */
    std::vector<glm::mat4> get_matrix_array(const std::string& name);
    std::vector<glm::mat4> get_matrix_array(int name_id);
    void set_matrix_array(const std::string& name, std::vector<glm::mat4> values);
    void set_matrix_array(int name_id, std::vector<glm::mat4> values);

    /**
     * TEXTURE
     */
    std::shared_ptr<Texture> get_texture(const std::string& name);
    std::shared_ptr<Texture> get_texture(int name_id);
    bool has_texture(const std::string& name);
    bool has_texture(int name_id);
    void set_texture(const std::string& name, Texture& value);
    void set_texture(int name_id, Texture& value); // Two more overloads after RenderTexture and RenderTextureSubElement added
    
    /**
     * TEXTURE OFFSET
     */
    glm::vec2 get_texture_offset(const std::string& name);
    glm::vec2 get_texture_offset(int name_id);
    void set_texture_offset(const std::string& name, glm::vec2 value);
    void set_texture_offset(int name_id, glm::vec2 value);
    
    /**
     * TEXTURE SCALE
     */
    glm::vec2 get_texture_scale(const std::string& name);
    glm::vec2 get_texture_scale(int name_id);
    void set_texture_scale(const std::string& name, glm::vec2 value);
    void set_texture_scale(int name_id, glm::vec2 value);
    
    /**
     * VECTOR
     */
    glm::vec4 get_vector(const std::string& name);
    glm::vec4 get_vector(int name_id);
    void set_vector(const std::string& name, glm::vec4 value);
    void set_vector(int name_id, glm::vec4 value);
    void set_vector(const std::string& name, glm::vec3 value);
    void set_vector(int name_id, glm::vec3 value);
    void set_vector(const std::string& name, glm::vec2 value);
    void set_vector(int name_id, glm::vec2 value);
    
    /**
     * VECTOR ARRAY
     */
    std::vector<glm::vec4> get_vector_array(const std::string& name);
    std::vector<glm::vec4> get_vector_array(int name_id);
    void set_vector_array(const std::string& name, std::vector<glm::vec4> values);
    void set_vector_array(int name_id, std::vector<glm::vec4> values);

    /**
     * PROPERTY
     */
    std::vector<std::string> get_property_names(MaterialPropertyType type);
    std::vector<std::string> get_property_names();
    bool has_property(const std::string& name);
    bool has_property(int name_id);
    int property_name_to_id(const std::string& name);

    void apply_property_override(int name_id, bool record_undo);
    bool is_property_overriden(const std::string& name);
    bool is_property_overriden(int name_id);
    void revert_all_property_overrides();
    void revert_property_override(const std::string& name);
    void revert_property_override(int name_id);

    bool is_property_locked(const std::string& name);
    bool is_property_locked(int name_id);
    bool is_property_locked_by_ancestor(const std::string& name);
    bool is_property_locked_by_ancestor(int name_id);
    void set_property_lock(const std::string& name, bool value);
    void set_property_lock(int name_id, bool value);

    /**
     * TEXTURE PROPERTY
     */
    std::vector<int> get_texture_property_name_ids();
    void get_texture_property_name_ids(std::vector<int> out_names);
    std::vector<std::string> get_texture_property_names(MaterialPropertyType type);

    /** 
     * KEYWORD
     */
    void disable_keyword(const std::string& keyword);
    void enable_keyword(const std::string& keyword);
    bool is_keyword_enabled(const std::string& keyword);
    void set_keyword(const std::string& keyword, bool value); // Change to reference to keyword object. That way no issue with non existing keyword

    /** 
     * PASS 
     */
    int find_pass(const std::string& pass_name);
    bool get_shader_pass_enabled(const std::string& pass_name);
    std::string get_pass_name(int pass);
    bool set_pass(int pass);
    void set_shader_pass_enabled(const std::string& pass_name, bool enabled);

    /**
     * TAG
     */
    std::string get_tag(const std::string& tag, bool search_fallbacks);
    std::string get_tag(const std::string& tag, bool search_fallbacks, const std::string& default_value);
    void set_override_tag(const std::string& tag, const std::string& val);

    /**
     * UTILITY
     */
    int compute_CRC();
    void copy_matching_properties_from_material(Material& mat);
    void lerp(Material& start, Material& end, float t);

    /**
     * Hierarchy
     */
    bool is_child_of(Material& ancestor);

private:
    /**
     * Internal Methods
     */
    void load_properties_from_shader();

public:
    enum MaterialGlobalIlluminationFlags {
        None,
        RealtimeEmissive,
        BakedEmissive,
        EmissivelsBlack,
        AnyEmissive
    };


public:
    /**
     * Some more getters and setters
     */
    Color get_main_color();
    void set_main_color(Color value);

    bool get_double_sided_GI();
    void set_double_sided_GI(bool value);

    bool get_enable_instancing() const;
    void set_enable_instancing(bool value);

    MaterialGlobalIlluminationFlags get_global_illumination_flags() const;
    void set_global_illumination_flags(MaterialGlobalIlluminationFlags flags);

    int get_render_queue() const;
    void set_render_queue(int value);

    Shader* get_shader() const;
    void set_shader(Shader* shader);

    std::vector<std::string> get_shader_keywords() const;
    

private:

    Color main_color_;

    bool double_sided_GI_;

    std::vector<std::string> enabled_keywords_;
    bool enable_instancing_;
    MaterialGlobalIlluminationFlags global_illumination_flags_;
    bool is_variant_;
    Texture main_texture_;
    glm::vec2 main_texture_offset_;
    glm::vec2 main_texture_scale_;
    Material* parent_;
    int pass_count_;
    int raw_render_queue_;
    int render_queue_;
    Shader* shader_;
    std::vector<std::string> shader_keywords_;

    std::unordered_map<int, Color> color_properties_;
    std::unordered_map<int, std::vector<Color>> color_array_properties_;
    std::unordered_map<int, float> float_properties_;
    std::unordered_map<int, std::vector<float>> float_array_properties_;
    std::unordered_map<int, int> int_properties_;
    std::unordered_map<int, glm::mat4> matrix_properties_;
    std::unordered_map<int, std::vector<glm::mat4>> matrix_array_properties_;
    std::unordered_map<int, Texture> texture_properties_;
    std::unordered_map<int, glm::vec2> texture_offset_properties_;
    std::unordered_map<int, glm::vec2> texture_scale_properties_;
    std::unordered_map<int, glm::vec4> vector_properties_;
    std::unordered_map<int, std::vector<glm::vec4>> vector_array_properties_;

    // ...

    std::unordered_map<std::string, int> name_to_id_;
    std::unordered_map<int, std::string> id_to_name_;

    std::unordered_set<std::string> keywords_;

    ShaderVariant current_variant_;

    std::unordered_map<std::string, std::string> tag_overrides_;
    std::unordered_map<std::string, int> pass_name_to_index_; 
    std::vector<bool> pass_enabled_;

    std::unordered_set<int> overridden_properties_;
    std::unordered_map<int, bool> property_locks_;
    std::unordered_set<int> ancestor_locked_properties_;

    uint32_t cached_crc_;
    bool crc_dirty_;

    std::vector<int> update_queue;
};

#endif // MATERIAL_HPP