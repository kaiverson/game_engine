#include "material.hpp"

// namespace {
//     void log_uniform_not_found(const std::string& name) {
//         std::cerr << "Material: Uniform '" << name << "' not found in shader program.\n";
//     }
// }

// //////////////////////////////
// // Shader/Uniform Functions //
// //////////////////////////////

// // Associates a shader with the material and resets texture unit assignment.
// void Material::set_shader(std::shared_ptr<Shader> shader) {
//     this->shader = shader;
//     next_texture_unit = 0;
// }

// // set float uniform; Logs error if not found.
// bool Material::set_uniform(const std::string &name, float value) {
//     GLuint location = glGetUniformLocation(shader->get_program(), name.c_str());
//     if (location == static_cast<GLuint>(-1)) {
//         log_uniform_not_found(name);
//         return false;
//     }

//     uniforms[name] = {location, value}; 
//     return true;
// }

// // set glm::vec3 uniform; Logs error if not found.
// bool Material::set_uniform(const std::string& name, glm::vec3 value) {
//     GLuint location = glGetUniformLocation(shader->get_program(), name.c_str());
//     if (location == static_cast<GLuint>(-1)) {
//         log_uniform_not_found(name);
//         return false;
//     }
//     uniforms[name] = {location, value}; 
//     return true;
// }

// // set glm::mat4 uniform; logs errors if not found.
// bool Material::set_uniform(const std::string& name, glm::mat4 value) {
//     GLuint location = glGetUniformLocation(shader->get_program(), name.c_str());
//     if (location == static_cast<GLuint>(-1)) {
//         log_uniform_not_found(name);
//         return false;
//     }
//     uniforms[name] = {location, value}; 
//     return true;
// }

// // Sets a texture uniform, assigns it a texture unit automatically.
// bool Material::set_uniform(const std::string& name, std::shared_ptr<Texture> texture) {
//     GLuint location = glGetUniformLocation(shader->get_program(), name.c_str());
//     if (location == static_cast<GLuint>(-1)) {
//         log_uniform_not_found(name);
//         return false;
//     }
//     int unit = next_texture_unit++;
//     texture_uniforms[name] = {location, texture, unit}; 
//     return true;
// }


// /////////////////////////////
// // Utility/Debug Functions //
// /////////////////////////////

// // Returns a human-readable string for a given GL type.
// std::string get_type_string(GLenum type) {
//     std::string type_string;
//     switch (type) {
//         case GL_FLOAT:         type_string = "float"; break;
//         case GL_FLOAT_VEC2:    type_string = "vec2"; break;
//         case GL_FLOAT_VEC3:    type_string = "vec3"; break;
//         case GL_FLOAT_VEC4:    type_string = "vec4"; break;
//         case GL_INT:           type_string = "int"; break;
//         case GL_INT_VEC2:      type_string = "ivec2"; break;
//         case GL_INT_VEC3:      type_string = "ivec3"; break;
//         case GL_INT_VEC4:      type_string = "ivec4"; break;
//         case GL_BOOL:          type_string = "bool"; break;
//         case GL_BOOL_VEC2:     type_string = "bvec2"; break;
//         case GL_BOOL_VEC3:     type_string = "bvec3"; break;
//         case GL_BOOL_VEC4:     type_string = "bvec4"; break;
//         case GL_FLOAT_MAT2:    type_string = "mat2"; break;
//         case GL_FLOAT_MAT3:    type_string = "mat3"; break;
//         case GL_FLOAT_MAT4:    type_string = "mat4"; break;
//         case GL_SAMPLER_2D:    type_string = "sampler2D"; break;
//         case GL_SAMPLER_CUBE:  type_string = "samplerCube"; break;
//         default:               type_string = "unknown"; break;
//     }
//     return type_string;
// }

// // Prints all active uniforms in the shader for debugging purposes.
// void Material::print_all_uniforms() {
//     GLint num_uniforms = 0;
//     glGetProgramiv(shader->get_program(), GL_ACTIVE_UNIFORMS, &num_uniforms);

//     std::cout << "Number of uniforms: " << num_uniforms << "\n";

//     for (GLint i = 0; i < num_uniforms; ++i) {
//         char name[256];
//         GLsizei length;
//         GLint size;
//         GLenum type;
//         glGetActiveUniform(shader->get_program(), i, sizeof(name), &length, &size, &type, name);
//         std::cout << "Uniform #" << i << ": " << get_type_string(type) << " " << name << "\n";
//     }
//     std::cout << "\n";
// }

// // Checks that every active uniform in the shader has been set; logs warnings otherwise.
// void Material::check_uniforms() {
//     GLint num_uniforms = 0;
//     glGetProgramiv(shader->get_program(), GL_ACTIVE_UNIFORMS, &num_uniforms);
//     std::unordered_map<std::string, std::pair<bool, GLenum>> uniform_set_map;

//     // build a map of shader uniforms.
//     for (GLint i = 0; i < num_uniforms; i++) {
//         char name[256];
//         GLsizei length;
//         GLint size;
//         GLenum type;
//         glGetActiveUniform(shader->get_program(), i, sizeof(name), &length, &size, &type, name);
//         uniform_set_map[name] = {false, type};
//     }

//     // Mark uniforms set via the regular uniform map.
//     for (const auto& [name, uniform] : uniforms) {
//         if (uniform_set_map.find(name) != uniform_set_map.end()) {
//             uniform_set_map[name].first = true;
//         }
//     }

//     for (const auto &[name, texture_uniform] : texture_uniforms) {
//         if (uniform_set_map.find(name) != uniform_set_map.end()) {
//             uniform_set_map[name].first = true;
//         }
//     }

//     bool all_set = true;
//     for (const auto &[name, pair] : uniform_set_map) {
//         const auto &[is_set, type] = pair;
//         if (!is_set) {
//             std::cerr << "Warning: uniform " << get_type_string(type) << name << " has not been set.\n";
//             all_set = false;
//         }
//     }
//     if (all_set) {
//         std::cout << "All uniforms set\n";
//     }

//     std::cout << "\n";
// }

// /////////////////////////////
// // Render State Management //
// /////////////////////////////

// void Material::set_blend_mode(BlendMode mode) { blend_mode = mode; }
// void Material::set_depth_test(bool enable) { depth_test = enable; }
// void Material::set_depth_write(bool enable) { depth_write = enable; }
// void Material::set_cull_mode(CullMode mode) { cull_mode = mode; }

// // Applies the material: sets rendering states and updates all uniforms and textures.
// void Material::apply() {
//     // Set blend mode. 
//     switch (blend_mode) {
//         case BlendMode::Opaque:
//             glDisable(GL_BLEND);
//             break;
//         case BlendMode::AlphaBlend:
//             glEnable(GL_BLEND);
//             glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//             break;
//         case BlendMode::Additive:
//             glEnable(GL_BLEND);
//             glBlendFunc(GL_ONE, GL_ONE);
//             break;
//     }

//     // Set depth test
//     depth_test ? glEnable(GL_DEPTH_TEST) : glDisable(GL_DEPTH_TEST);
//     glDepthMask(depth_write ? GL_TRUE : GL_FALSE);

//     // Set face culling
//     switch (cull_mode) {
//         case CullMode::None:
//             glDisable(GL_CULL_FACE);
//             break;
//         case CullMode::Back:
//             glEnable(GL_CULL_FACE); 
//             glCullFace(GL_BACK);
//             break;
//         case CullMode::Front:
//             glEnable(GL_CULL_FACE);
//             glCullFace(GL_FRONT);
//             break;
//     }

//     // Activate shader
//     shader->use();

//     // Upload regular uniforms.
//     for (const auto &[name, uniform] : uniforms) {
//         std::visit([&](auto &&value) {
//             using T = std::decay_t<decltype(value)>;

//             if constexpr (std::is_same_v<T, float>) {
//                 glUniform1f(uniform.location, value);

//             } else if constexpr (std::is_same_v<T, glm::vec3>) {
//                 glUniform3fv(uniform.location, 1, glm::value_ptr(value));

//             } else if constexpr (std::is_same_v<T, glm::mat4>) {
//                 glUniformMatrix4fv(uniform.location, 1, GL_FALSE, glm::value_ptr(value));

//             }
//         }, uniform.value);
//     }

//     // Bind and update texture uniforms.
//     for (const auto &[name, texture_uniform] : texture_uniforms) {
//         glActiveTexture(GL_TEXTURE0 + texture_uniform.unit);
//         texture_uniform.texture->bind();
//         glUniform1i(texture_uniform.location, texture_uniform.unit);
//     }
// }

// ///////////////////////////
// // ImGui Debug/Editor UI //
// ///////////////////////////

// // Displays and allows editing of uniforms via ImGui.
// // Displays and allows editing of uniforms via ImGui.
// void Material::draw_uniforms_gui() {
//     // Iterate over basic uniforms.
//     for (auto& [name, uniform] : uniforms) {
//         ImGui::Text("Uniform: %s", name.c_str());
//         if (std::holds_alternative<float>(uniform.value)) {
//             float& value = std::get<float>(uniform.value);
//             if (ImGui::SliderFloat(name.c_str(), &value, 0.0f, 1.0f)) {
//                 set_uniform(name, value);
//             }
//         } else if (std::holds_alternative<glm::vec3>(uniform.value)) {
//             glm::vec3& value = std::get<glm::vec3>(uniform.value);
//             if (ImGui::ColorEdit3(name.c_str(), glm::value_ptr(value))) {
//                 set_uniform(name, value);
//             }
//         } else if (std::holds_alternative<glm::mat4>(uniform.value)) {
//             // TODO: Implement a proper matrix editor.
//             ImGui::Text("Matrix4x4 editing not implemented");
//         }
//     }
    
//     // Iterate over texture uniforms.
//     for (auto& [name, texture_uniform] : texture_uniforms) {
//         ImGui::Text("Texture Uniform: %s", name.c_str());
//         if (texture_uniform.texture) {
//             ImGui::Text("Texture Unit: %d", texture_uniform.unit);
//             // TODO: Add UI control to change or preview the texture.
//             ImGui::Text("Texture editing not implemented.");
//         } else {
//             ImGui::Text("No texture assigned");
//         }
//     }
// }




/**
 * Constructor.
 */
// Material::Material(std::string name, ctor_key key) : Object(name, key) {}

/**
 * Destructor.
 */
Material::~Material() {} 

void Material::apply() const {}



/**
 * BUFFER
 */
void Material::get_buffer(const std::string& name) {} // create/return a GraphicsBufferHandle, also figure out what that is.
bool Material::has_buffer(const std::string& name) {}
bool Material::has_buffer(int name_id) {}
void Material::set_buffer(const std::string& name, float f) {} // ADD ComputeBuffer
void Material::set_buffer(int name_id, float f) {}
void Material::set_buffer(const std::string& name, int i) {} // ADD GraphicsBuffer
void Material::set_buffer(int name_id, int i) {}

/**
 * COLOR
 */
Color Material::get_color(const std::string& name) {}
Color Material::get_color(int name_id) {
    auto it = color_properties_.find(name_id);
    if (it != color_properties_.end()) {
        return color_properties_[name_id];
    }
    return Color::magenta();
}
bool Material::has_color(const std::string& name) {}
bool Material::has_color(int name_id) {
    return color_properties_.find(name_id) != color_properties_.end();
}
void Material::set_color(const std::string& name, Color value) {} 
void Material::set_color(int name_id, Color value) {
    if (has_color(name_id)) {
        color_properties_[name_id] = value;
        crc_dirty_ = true;
    }
} 

/**
 * COLOR ARRAY
 */
std::vector<Color> Material::get_color_array(const std::string& name) {}

std::vector<Color> Material::get_color_array(int name_id) {
    auto color_array = color_array_properties_.find(name_id);
    if (color_array != color_array_properties_.end()) {
        return color_array->second;
    }
}

void Material::set_color_array(const std::string& name, std::vector<Color> value) {}

void Material::set_color_array(int name_id, std::vector<Color> value) {
    auto color_array = color_array_properties_.find(name_id);
    if (color_array != color_array_properties_.end()) {
        color_array->second = value;
        crc_dirty_ = true;
    }
}

/**
 * CONSTANT BUFFER
 */
void Material::get_constant_buffer(const std::string& name) {} // return Graphics Buffer Handle
bool Material::has_constant_buffer(const std::string& name) {}
bool Material::has_constant_buffer(int name_id) {}
void Material::set_constant_buffer() {} // Come back to this with Compute/Graphics buffers

/**
 * FLOAT
 */
float Material::get_float(const std::string& name) {
    int id = property_name_to_id(name);
    return get_float(id);
}

float Material::get_float(int name_id) {
    auto it = float_properties_.find(name_id); 
    if (it != float_properties_.end()) 
        return it->second;

    return 0.0f;
}

bool Material::has_float(const std::string& name) {
    int id = property_name_to_id(name);
    return id >= 0 && has_float(id);
}

bool Material::has_float(int name_id) {
    return float_properties_.find(name_id) != float_properties_.end();
}

void Material::set_float(const std::string& name, float value) {
    int id = property_name_to_id(name);
    set_float(id, value);
}

void Material::set_float(int name_id, float value) {
    if (has_float(name_id)) {
        float_properties_[name_id] = value;
        crc_dirty_ = true;
    }
}

/**
 * FLOAT ARRAY
 */
std::vector<float> Material::get_float_array(const std::string& name) {
    int id = property_name_to_id(name);
    return get_float_array(id);
}

std::vector<float> Material::get_float_array(int name_id) {
    auto it = float_array_properties_.find(name_id);
    if (it != float_array_properties_.end())
        return it->second;

    return {};
}

void Material::set_float_array(const std::string& name, std::vector<float> values) {
    int id = property_name_to_id(name);
    set_float_array(id, values);
}

void Material::set_float_array(int name_id, std::vector<float> values) {
    auto float_array = float_array_properties_.find(name_id);
    if (float_array != float_array_properties_.end()) {
        float_array->second = values;
        crc_dirty_ = true;
    }
}

/**
 * INTEGER
 */
int Material::get_integer(const std::string& name) {
    int id = property_name_to_id(name);
    return get_integer(id);
}

int Material::get_integer(int name_id) {
    auto it = int_properties_.find(name_id); 
    if (it != int_properties_.end()) 
        return it->second;

    return 0;
}

bool Material::has_integer(const std::string& name) {
    auto it_id = name_to_id_.find(name);
    return it_id != name_to_id_.end() && has_integer(it_id->second);
}

bool Material::has_integer(int name_id) {
    return int_properties_.find(name_id) != int_properties_.end();
}

void Material::set_integer(const std::string& name, int value) {
    auto it_id = name_to_id_.find(name);
    if (it_id == name_to_id_.end()) {
        return;
    }
    int name_id = it_id->second;
    if (has_integer(name_id)) {
        float_properties_[name_id];
        crc_dirty_ = true;
    }
}

void Material::set_integer(int name_id, int value) {
    if (has_integer(name_id)) {
        int_properties_[name_id] = value;
        crc_dirty_ = true;
    }
}

/**
 * MATRIX
 */
glm::mat4 Material::get_matrix(const std::string& name) {
    int id = property_name_to_id(name);
    return get_matrix(id);
}

glm::mat4 Material::get_matrix(int name_id) {
    auto it = matrix_properties_.find(name_id);
    if (it != matrix_properties_.end())
        return it->second;

    return glm::mat4();
}

bool Material::has_matrix(const std::string& name) {}
bool Material::has_matrix(int name_id) {}
void Material::set_matrix(const std::string& name, glm::mat4 value) {}
void Material::set_matrix(int name_id, glm::mat4 value) {}

/**
 * MATRIX ARRAY
 */
std::vector<glm::mat4> Material::get_matrix_array(const std::string& name) {
    int id = property_name_to_id(name);
    return get_matrix_array(id);
}

std::vector<glm::mat4> Material::get_matrix_array(int name_id) {
    auto it = matrix_array_properties_.find(name_id);
    if (it != matrix_array_properties_.end()) 
        return it->second;

    return {};
}

void Material::set_matrix_array(const std::string& name, std::vector<glm::mat4> values) {}
void Material::set_matrix_array(int name_id, std::vector<glm::mat4> values) {}

/**
 * TEXTURE
 */
std::shared_ptr<Texture> Material::get_texture(const std::string& name) {}
std::shared_ptr<Texture> Material::get_texture(int name_id) {}
bool Material::has_texture(const std::string& name) {}
bool Material::has_texture(int name_id) {}
void Material::set_texture(const std::string& name, Texture& value) {}
void Material::set_texture(int name_id, Texture& value) {} // Two more overloads after RenderTexture and RenderTextureSubElement added

/**
 * TEXTURE OFFSET
 */
glm::vec2 Material::get_texture_offset(const std::string& name) {
    int id = property_name_to_id(name);
    return get_texture_offset(id);
}

glm::vec2 Material::get_texture_offset(int name_id) {
    auto it = texture_offset_properties_.find(name_id);
    if (it != texture_offset_properties_.end())
        return it->second;

    return {};
}

void Material::set_texture_offset(const std::string& name, glm::vec2 value) {}
void Material::set_texture_offset(int name_id, glm::vec2 value) {}

/**
 * TEXTURE SCALE
 */
glm::vec2 Material::get_texture_scale(const std::string& name) {
    int id = property_name_to_id(name);
    return get_texture_scale(id);
}

glm::vec2 Material::get_texture_scale(int name_id) {
    auto it = texture_scale_properties_.find(name_id);
    if (it != texture_offset_properties_.end())
        return it->second;

    return {};
}

void Material::set_texture_scale(const std::string& name, glm::vec2 value) {}
void Material::set_texture_scale(int name_id, glm::vec2 value) {}

/**
 * VECTOR
 */
glm::vec4 Material::get_vector(const std::string& name) {
    int id = property_name_to_id(name);
    return get_vector(id);
}

glm::vec4 Material::get_vector(int name_id) {
    auto it = vector_properties_.find(name_id);
    if (it != vector_properties_.end())
        return it->second;

    return {};
}

void Material::set_vector(const std::string& name, glm::vec4 value) {}
void Material::set_vector(int name_id, glm::vec4 value) {}
void Material::set_vector(const std::string& name, glm::vec3 value) {}
void Material::set_vector(int name_id, glm::vec3 value) {}
void Material::set_vector(const std::string& name, glm::vec2 value) {}
void Material::set_vector(int name_id, glm::vec2 value) {}

/**
 * VECTOR ARRAY
 */
std::vector<glm::vec4> Material::get_vector_array(const std::string& name) {
    int id = property_name_to_id(name);
    return get_vector_array(id);
}

std::vector<glm::vec4> Material::get_vector_array(int name_id) {
    auto it = vector_array_properties_.find(name_id);
    if (it != vector_array_properties_.end())
        return it->second;

    return {};
}

void Material::set_vector_array(const std::string& name, std::vector<glm::vec4> values) {}
void Material::set_vector_array(int name_id, std::vector<glm::vec4> values) {}

/**
 * PROPERTY
 */
std::vector<std::string> Material::get_property_names(MaterialPropertyType type) {}

std::vector<std::string> Material::get_property_names() {
    std::vector<std::string> names;
    for (auto& [name, id] : name_to_id_) {
        names.push_back(name);
    }

    return names;
}

bool Material::has_property(const std::string& name) {
    int id = property_name_to_id(name);
    return has_property(id);
}

bool Material::has_property(int name_id) {
    return 
    color_array_properties_.count(name_id) ||
    float_properties_.count(name_id) || 
    float_array_properties_.count(name_id) || 
    int_properties_.count(name_id) ||
    matrix_properties_.count(name_id) || 
    matrix_array_properties_.count(name_id) ||
    texture_properties_.count(name_id) ||
    texture_offset_properties_.count(name_id) || 
    texture_scale_properties_.count(name_id) ||
    vector_properties_.count(name_id) ||
    vector_array_properties_.count(name_id);
}

int Material::property_name_to_id(const std::string& name) {
    auto id = name_to_id_.find(name);
    if (id != name_to_id_.end()) {
        return id->second;
    }

    return -1;
}



void Material::apply_property_override(int name_id, bool record_undo) {}
bool Material::is_property_overriden(const std::string& name) {}
bool Material::is_property_overriden(int name_id) {}
void Material::revert_all_property_overrides() {}
void Material::revert_property_override(const std::string& name) {}
void Material::revert_property_override(int name_id) {}



bool Material::is_property_locked(const std::string& name) {}
bool Material::is_property_locked(int name_id) {}
bool Material::is_property_locked_by_ancestor(const std::string& name) {}
bool Material::is_property_locked_by_ancestor(int name_id) {}
void Material::set_property_lock(const std::string& name, bool value) {}
void Material::set_property_lock(int name_id, bool value) {}

/**
 * TEXTURE PROPERTY
 */
std::vector<int> Material::get_texture_property_name_ids() {}
void Material::get_texture_property_name_ids(std::vector<int> out_names) {}
std::vector<std::string> Material::get_texture_property_names(MaterialPropertyType type) {}

/** 
 * KEYWORD
 */
void Material::disable_keyword(const std::string& keyword) {}
void Material::enable_keyword(const std::string& keyword) {}
bool Material::is_keyword_enabled(const std::string& keyword) {}
void Material::set_keyword(const std::string& keyword, bool value) {} // Change to reference to keyword object. That way no issue with non existing keyword

/** 
 * PASS 
 */
int Material::find_pass(const std::string& pass_name) {}
bool Material::get_shader_pass_enabled(const std::string& pass_name) {}
std::string Material::get_pass_name(int pass) {}
bool Material::set_pass(int pass) {}
void Material::set_shader_pass_enabled(const std::string& pass_name, bool enabled) {}

/**
 * TAG
 */
std::string Material::get_tag(const std::string& tag, bool search_fallbacks) {}
std::string Material::get_tag(const std::string& tag, bool search_fallbacks, const std::string& default_value) {}
void Material::set_override_tag(const std::string& tag, const std::string& val) {}

/**
 * UTILITY
 */
int Material::compute_CRC() {}
void Material::copy_matching_properties_from_material(Material& mat) {}
void Material::lerp(Material& start, Material& end, float t) {}

/**
 * Hierarchy
 */
bool Material::is_child_of(Material& ancestor) {}




/**
 * Internal Methods
 */



// void Material::check_uniforms() {
//     GLint num_uniforms = 0;
//     glGetProgramiv(shader->get_program(), GL_ACTIVE_UNIFORMS, &num_uniforms);
//     std::unordered_map<std::string, std::pair<bool, GLenum>> uniform_set_map;

//     // build a map of shader uniforms.
//     for (GLint i = 0; i < num_uniforms; i++) {
//         char name[256];
//         GLsizei length;
//         GLint size;
//         GLenum type;
//         glGetActiveUniform(shader->get_program(), i, sizeof(name), &length, &size, &type, name);
//         uniform_set_map[name] = {false, type};
//     }

//     // Mark uniforms set via the regular uniform map.
//     for (const auto& [name, uniform] : uniforms) {
//         if (uniform_set_map.find(name) != uniform_set_map.end()) {
//             uniform_set_map[name].first = true;
//         }
//     }

//     for (const auto &[name, texture_uniform] : texture_uniforms) {
//         if (uniform_set_map.find(name) != uniform_set_map.end()) {
//             uniform_set_map[name].first = true;
//         }
//     }

//     bool all_set = true;
//     for (const auto &[name, pair] : uniform_set_map) {
//         const auto &[is_set, type] = pair;
//         if (!is_set) {
//             std::cerr << "Warning: uniform " << get_type_string(type) << name << " has not been set.\n";
//             all_set = false;
//         }
//     }
//     if (all_set) {
//         std::cout << "All uniforms set\n";
//     }

//     std::cout << "\n";
// }




/**
 * Some more getters and setters
 */
Color Material::get_main_color() { return main_color_;}
void Material::set_main_color(Color value) { main_color_ = value; crc_dirty_ = true; }

bool Material::get_double_sided_GI() { return double_sided_GI_;}
void Material::set_double_sided_GI(bool value) { double_sided_GI_ = value; crc_dirty_ = true; }

bool Material::get_enable_instancing() const { return enable_instancing_; }
void Material::set_enable_instancing(bool value) { enable_instancing_ = value; crc_dirty_ = true; }

Material::MaterialGlobalIlluminationFlags Material::get_global_illumination_flags() const { return global_illumination_flags_; } 
void Material::set_global_illumination_flags(MaterialGlobalIlluminationFlags flags) {global_illumination_flags_ = flags; crc_dirty_ = true;}

int Material::get_render_queue() const { return render_queue_; } 
void Material::set_render_queue(int value) { render_queue_ = value; crc_dirty_ = true; }

Shader* Material::get_shader() const { return shader_; } 
void Material::set_shader(Shader* shader) {shader_ = shader; crc_dirty_ = true; }

std::vector<std::string> Material::get_shader_keywords() const { std::vector<std::string> keywords = shader_keywords_; return keywords; } 