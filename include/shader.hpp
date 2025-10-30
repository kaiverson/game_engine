#ifndef SHADER_HPP
#define SHADER_HPP

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <string>
#include <fstream> 
#include <sstream>
#include <iostream>
#include <unordered_set>

// #include "shader_variant.hpp"
// #include "shader_property.hpp"

class ShaderTagId {};

enum class ShaderPropertyType {
    Color,
    Vector,
    Float,
    Range,
    Texture,
    Int
};

enum class ShaderPropertyFlags {
    None,
    HideInInspector,
    PerRendererData,
    NoScaleOffset,
    Normal,
    HDR,
    Gamma,
    NonModifiableTextureData,
    MainTexture,
    MainColor
};

class ShaderProperty {
public:
    std::string name;
    GLenum type;
    GLint size;
    GLint location;     // -1 if in UBO
    GLint block_index;
    GLint offset;       // if in UBO
};

/**
 * @class Shader
 * @brief Defines shader source code, properties, and keywords. Acts as a template for materials.
 *
 * The Shader class manages the source code, properties, and keywords of a shader.
 * It creates and caches ShaderVariants based on keywords and provides metadata
 * about shader properties to materials.
 */
class Shader {
public:
    /**
     * @brief Constructs a new Shader object from separate vertex and fragment shader files.
     * @param vert_file The path to the vertex shader file.
     * @param frag_file The path to the fragment shader file.
     */
    Shader(const std::string& vert_file, const std::string& frag_file);

    /**
     * @brief Constructs a new Shader object from a single file prefix.
     *
     * This constructor appends ".vert" and ".frag" to the prefix to load the vertex and fragment shaders.
     * It then calls the constructor that takes separate vertex and fragment shader files.
     *
     * @param file_prefix The common prefix for the vertex and fragment shader files.
     */
    Shader(const std::string& file_prefix);

    /**
     * @brief Destroys the Shader object and releases resources. 
     */
    ~Shader();

//     /**
//      * @brief Gets a shader variant based on the provided keywords.
//      * @param keywords A set of keywords defining the shader variant.
//      * @return A reference to the ShaderVariant.
//      */
//     // ShaderVariant& get_variant(const std::unordered_set<std::string>& keywords);

//     /**
//      * @brief Recompiles all shader variants.
//      *
//      * This method is typically called when the shader source code changes.
//      */
//     void recompile_all_variants();

//     /**
//      * @brief Gets the properties (uniforms) defined by the shader.
//      * @return A constant reference to the vector of ShaderProperty objects.
//      */
//     const std::vector<ShaderProperty>& get_properties() const;

//     /**
//      * @brief Queries active uniforms from the shader source code and populates the properties.
//      *
//      * This method parses the shader source code to extract uniform metadata.
//      */
//     void query_properties();

//     /**
//      * @brief Gets the name of the shader.
//      * @return The name of the shader.
//      */
//     const std::string& get_name() const;
    
//     /**
//      * @brief Gets the source code of the shader.
//      * @return The source code of the shader.
//      */
//     const std::string& get_source_code() const;
    
//     /**
//      * @brief Sets the source code of the shader.
//      * @param source_code The new source code for the shader.
//      */
//     void set_source_code(const std::string& source_code);

// private:

//     /**
//      * @brief Constructs a new Shader object.
//      * @param name The of the shader.
//      * @param source_code The source code of the shader.
//      *
//      */
//     Shader(const std::string& name, const std::string& source_code);

//     std::string name_;
//     std::string source_code_;
//     // std::unordered_map<ShaderVariantKey, ShaderVariant> variants;
//     std::vector<ShaderProperty> properties_;
//     std::unordered_set<std::string> keywords_;



public:
    Shader();

    ShaderTagId find_pass_tag_value();
    int find_property_index(std::string property_name);
    void find_subshader_tag_value();
    bool find_texture_stack(int property_index, std::string* stack_name_out, int layer_index_out);
    
    Shader* get_dependency(std::string name);
    int get_pass_count_in_subshader(int subshader_index);
    
    std::vector<std::string> get_property_attributes(int property_index);
    int get_property_count();
    float get_property_default_float_value(int property_index);
    int get_property_default_int_value(int property_index);
    glm::vec4 get_property_default_vector_value(int property_index);
    std::string get_property_description(int property_index);
    ShaderPropertyFlags get_property_flags(int property_index);
    std::string get_property_name(int property_index);
    int get_property_name_id(int property_index);
    glm::vec2 get_property_range_limits(int property_index);
    void get_property_texture_default_name();
    std::string get_property_texture_dimension(int property_index);
    ShaderPropertyType get_property_type(int property_index);


public:
    void is_supported();
    bool is_supported_;

    std::vector<std::string> keyword_space;
    int maximum_LOD;
    int pass_count;
    int render_queue;
    int subshader_count;

    static std::vector<std::string> enabled_global_keywords;
    static std::vector<std::string> global_keywords;
    static int global_maximum_LOD;
    static int global_render_pipeline;
    static int maximum_chunks_override;

private:
    GLuint program_;
    int property_count_;
    std::vector<ShaderProperty> properties_;

    GLint get_property_location_(int property_index);
    void reflect_uniforms_();

};

#endif // SHADER_HPP