#ifndef SHADER_VARIANT_HPP_
#define SHADER_VARIANT_HPP_

#include <memory>
#include <string>

/** 
 * @class ShaderVariantKey
 * @brief Represents a uniqueidentifier for a shader variant
 * 
 * The ShaderVariantKey is based on a set of keywords that define the features
 * or settings enabled for the shader variant.
*/
class ShaderVariantKey {
public:
    ShaderVariantKey() = default;

    /**
     * @brief Adds a keyword to the key.
     * @param keyword The keyword to add.
     */
    void add_keyword(const std::string& keywords);

    /**
     * @brief Removes a keyword from the key.
     * @param keyword The keyword to remove.
     */
    void remove_keyword(const std::string& keyword);

    /**
     * @brief Checks if the key constains a specific keyword.
     * @param keyword The keyword to check.
     * @return True if the keyword exists, false otherwise.
     */
    bool has_keyword(const std::string& keyword);

    /**
     * @brief Gets the hash of the key for use in unordered containers.
     * @return The has value of the key.
     */
    size_t hash() const;

    /**
     * @brief Equality operator for comparing two keys.
     */
    bool operator==(const ShaderVariantKey& other) const;

private:
    std::unordered_set<std::string> _keywords;
};


class ShaderHandle {
public:
    virtual ~ShaderHandle() = default;
    virtual void bind() const = 0;
    virtual void release() = 0;    
};

class GLShaderHandle : public ShaderHandle {
public:
    GLuint program_id;

    GLShaderHandle(GLuint id) : program_id(id) {}
    void bind() const override { glUseProgram(program_id); }
    void release() override { glDeleteProgram(program_id); }
};


/**
 * @class ShaderVariant
 * @brief Represents a specific variant of a shader program.
 * 
 * A ShaderVariant is identified by a ShaderVariantKey and manages the compiled
 * shader program through a ShaderHandle.
 */
class ShaderVariant {
    friend class Shader;

public:
    void bind() const;

    void release();

    int get_uniform_location(const std::string& name);

    /**
     * @brief Gets the key associated with this shader variant. 
     * @return The ShaderVariantKey.
     */
    const ShaderVariantKey& get_key() const;

    const std::unordered_set<std::string>& get_keywords();

    /**
     * @brief Gets the handle to the shader program.
     * @return The ShaderHandle.
     */
    const ShaderHandle& get_handle() const;

    /**
     * @
     */

private:
    /**
     * Constructor.
     */
    ShaderVariant() = default;

    ShaderVariantKey _key;
    std::unique_ptr<ShaderHandle> _handle;
    std::unordered_set<std::string> _keywords;
    std::unordered_map<std::string, int> _uniform_locations;
};

#endif /* SHADER_VARIANT_HPP_ */