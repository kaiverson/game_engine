#include "shader.hpp"

    /**
     * @brief Constructs a new Shader object from separate vertex and fragment shader files.
     * @param vert_file The path to the vertex shader file.
     * @param frag_file The path to the fragment shader file.
     */
    Shader::Shader(const std::string& vert_file, const std::string& frag_file) {
        std::ifstream vert_stream(vert_file);
        if (!vert_stream.is_open()) {
            throw std::runtime_error("Failed to open vertex shader file: " + vert_file);
        }
        std::stringstream vert_buffer;
        vert_buffer << vert_stream.rdbuf();
        std::string vertex_code = vert_buffer.str();

        std::ifstream frag_stream(frag_file);
        if (!frag_stream.is_open()) {
            throw std::runtime_error("Failed to open fragment shader file: " + frag_file);
        }
        std::stringstream frag_buffer;
        frag_buffer << frag_stream.rdbuf();
        std::string fragment_code = frag_buffer.str();

        std::string combined_source_code = "#type vertex\n" + vertex_code + "\n#type fragment\n" + fragment_code;

        *this = Shader(vert_file + " + " + frag_file, combined_source_code);
    }

    /**
     * @brief Constructs a new Shader object from a single file prefix.
     *
     * This constructor appends ".vert" and ".frag" to the prefix to load the vertex and fragment shaders.
     * It then calls the constructor that takes separate vertex and fragment shader files.
     *
     * @param file_prefix The common prefix for the vertex and fragment shader files.
     */
    Shader::Shader(const std::string& file_prefix) 
        : Shader(file_prefix + ".vert", file_prefix + ".frag") {}



Shader::Shader() {

    // Reflect active uniforms & attributes
    reflect_uniforms_();


}


ShaderTagId Shader::find_pass_tag_value() {}
int Shader::find_property_index(std::string property_name) {}
void Shader::find_subshader_tag_value() {}
bool Shader::find_texture_stack(int property_index, std::string* stack_name_out, int layer_index_out) {}

Shader* Shader::get_dependency(std::string name) {}
int Shader::get_pass_count_in_subshader(int subshader_index) {}

std::vector<std::string> Shader::get_property_attributes(int property_index) {}

int Shader::get_property_count() {
    return property_count_;
}

float Shader::get_property_default_float_value(int property_index) {}
int Shader::get_property_default_int_value(int property_index) {}
glm::vec4 Shader::get_property_default_vector_value(int property_index) {}
std::string Shader::get_property_description(int property_index) {}
ShaderPropertyFlags Shader::get_property_flags(int property_index) {}


std::string Shader::get_property_name(int property_index) {
    return properties_[property_index].name;
}

int Shader::get_property_name_id(int property_index) {
    return static_cast<int>(properties_[property_index].location);
}

glm::vec2 Shader::get_property_range_limits(int property_index) {}
void Shader::get_property_texture_default_name() {}
std::string Shader::get_property_texture_dimension(int property_index) {}
ShaderPropertyType Shader::get_property_type(int property_index) {}

GLint Shader::get_property_location_(int property_index) {
    return properties_[property_index].location;
}

void Shader::reflect_uniforms_() {
    properties_.clear();

    glGetProgramiv(program_, GL_ACTIVE_UNIFORMS, &property_count_);
    char name_buf[256];

    for (GLint i = 0; i < property_count_; i++) {
        GLsizei length;
        ShaderProperty property;
        glGetActiveUniform(
            program_, 
            i, 
            sizeof(name_buf), 
            &length, 
            &property.size, 
            &property.type, 
            name_buf
        );

        property.name = std::string(name_buf, length);
        property.location = glGetUniformLocation(program_, property.name.c_str());
        property.block_index = glGetUniformBlockIndex(program_, property.name.c_str());

        if (property.block_index >= 0) {
            GLint offset;
            glGetActiveUniformsiv(
                program_, 
                1, 
                (GLuint*)&i, 
                GL_UNIFORM_OFFSET,
                &offset
            );
            property.offset = offset;
        } else {
            property.offset = -1;
        }

        properties_.push_back(property);
    }
}
