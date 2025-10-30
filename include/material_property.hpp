#ifndef MATERIAL_PROPERTY_HPP_
#define MATERIAL_PROPERTY_HPP_

#include <string>
#include <variant>
#include <memory>

#include <glm/glm.hpp>

#include "texture.hpp"

using MaterialValue = std::variant<
    float,
    int, 
    bool,
    glm::vec2,
    glm::vec3,
    glm::vec4,
    glm::mat3, 
    glm::mat4,
    std::shared_ptr<Texture>
>;

enum class MaterialPropertyType {
    Float,
    Int,
    Vector,
    Matrix,
    Texture,
    ConstantBuffer,
    ComputeBuffer
};


class MaterialProperty {
public:
    std::string name;
    MaterialValue value;
    MaterialValue default_value;

    MaterialProperty(const std::string& name, const MaterialValue& default_value) 
        : name(name), default_value(default_value), value(default_value) {}
};

#endif /* MATERIAL_PROPERTY_HPP_ */