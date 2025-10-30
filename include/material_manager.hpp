#ifndef MATERIAL_MANAGER_HPP_
#define MATERIAL_MANAGER_HPP_

#include <unordered_map>
#include <string>

#include "shader.hpp"
#include "material.hpp"

class MaterialManager {
public:

    /**
     * 
     */
    Material* create_material(const std::string& name, Shader* shader);

    Material* load_material(const std::string& path);
};

#endif /* MATERIAL_MANAGER_HPP_ */