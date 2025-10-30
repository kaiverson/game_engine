#ifndef SHADER_PROPERTY_HPP_
#define SHADER_PROPERTY_HPP_

#include <string>

#include "material_property.hpp"

class ShaderProperty {
    friend class Shader;
    friend class MaterialProperty;

public:

    enum class Type {
        Float, Int, Bool, 
        Vec2, Vec3, Vec4, 
        Mat3, Mat4, 
        Texture2D
    };

    std::string name;
    Type type;
    MaterialValue default_value;

    std::string display_name;
    float min, max;

    ShaderProperty(
        const std::string& name,
        Type type,
        const MaterialValue& default_value,
        const std::string& display_name = "",
        float min = 0.0f,
        float max = 1.0f
    ) : name(name), type(type), default_value(default_value),
    display_name(display_name.empty() ? name : display_name),
    min(min), max(max) {}
};

#endif