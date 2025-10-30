#ifndef SHADER_COMPILER_HPP_
#define SHADER_COMPILER_HPP_

#include <unordered_set>

#include "shader.hpp"
#include "shader_variant.hpp"

class ShaderCompiler {
public:
    ShaderVariant Compile(const ShaderSource& source, const std::unordered_set<std::string>& keywords);
};

#endif /* SHADER_COMPILER_HPP_ */