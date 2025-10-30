#ifndef GRAPHICS_BUFFER_HPP
#define GRAPHICS_BUFFER_HPP

#include "graphics_buffer_handle.hpp"

#include <algorithm>
#include <cstdint>
#include <glad/glad.h>
#include <iostream>
#include <span>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

class GraphicsBuffer {
public: 

    enum class Target : uint32_t {
        Vertex = 1u << 0,
        Index = 1u << 1,
        CopySource = 1u << 2,
        CopyDestination = 1u << 3,
        Structured = 1u << 4,
        Raw = 1u << 5,
        Append = 1u << 6,
        Counter = 1u << 7,
        IndirectArguments = 1u << 8,
        Constant = 1u << 9
    };

    enum class UsageFlags : uint32_t {
        None = 0,
        LockBufferForWrite = 1u << 0,
    };

public:
    // Disable Copy
    GraphicsBuffer(const GraphicsBuffer&) = delete;
    GraphicsBuffer& operator=(const GraphicsBuffer&) = delete;

    // Enable Move
    GraphicsBuffer(GraphicsBuffer&& other) noexcept {
        move_from(std::move(other));
    }
    GraphicsBuffer& operator=(GraphicsBuffer&& other) noexcept {
        if (this != &other) {
            release();
            move_from(std::move(other));
        }
        return *this;
    }

    GraphicsBuffer(Target target, UsageFlags usage_flags, int count, int stride, GLenum usage_for_gl = GL_DYNAMIC_DRAW) 
        : m_buffer_id(0), 
          m_target(target), 
          m_usage_flags(usage_flags), 
          m_count(count), 
          m_stride(stride) 
        {
            if (m_count <= 0) throw std::invalid_argument("count must be > 0");
            if (m_stride <= 0) throw std::invalid_argument("stride must be > 0");

            glGenBuffers(1, &m_buffer_id);
            if (m_buffer_id == 0) throw std::runtime_error("glGenBuffers failed");

            const GLsizeiptr total_size = static_cast<GLsizeiptr>(m_count) * static_cast<GLsizeiptr>(m_stride);
            GLenum target_gl = resolve_target(m_target);

            glBindBuffer(target_gl, m_buffer_id);
            glBufferData(target_gl, total_size, nullptr, usage_for_gl);
            glBindBuffer(target_gl, 0);
        }

    ~GraphicsBuffer() {
        if (m_mapped_ptr != nullptr) {
            GLenum target_gl = resolve_target(m_target);
            glBindBuffer(target_gl, m_buffer_id);
            glUnmapBuffer(target_gl);
            glBindBuffer(target_gl, 0);
            m_mapped_ptr = nullptr;
        }
        release();
    }

public: 
    bool is_valid() const noexcept { return m_buffer_id != 0u; }

    template <typename T> 
    std::span<T> lock_buffer_for_write(int buffer_start_index, int count) {
        if (m_usage_flags != UsageFlags::LockBufferForWrite) 
            throw std::runtime_error("Buffer not created with LockBufferForWrite usage flag.");

        if (buffer_start_index < 0 || buffer_start_index + count > m_count) 
            throw std::out_of_range("Lock range is out of buffer bounds.");

        GLenum target = resolve_target(m_target);
        glBindBuffer(target, m_buffer_id);

        void* ptr = glMapBufferRange(
                        target,
                        static_cast<GLintptr>(buffer_start_index) * m_stride,
                        static_cast<GLsizeiptr>(count) * m_stride,
                        GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_RANGE_BIT
                    );

        glBindBuffer(target, 0);

        if (!ptr)
            throw std::runtime_error("Failed to map buffer for write.");

        m_mapped_ptr = ptr;
        m_mapped_target = target;

        return std::span<T>(reinterpret_cast<T*>(ptr), count);
    }

    void unlock_buffer_after_write(int count_written) {
        if (!m_mapped_ptr)
            throw std::runtime_error("Buffer not mapped for writing.");

        glBindBuffer(m_mapped_target, m_buffer_id);
        glUnmapBuffer(m_mapped_target);
        glBindBuffer(m_mapped_target, 0);
        m_mapped_ptr = nullptr;
        m_mapped_target = 0;
    }

    template <typename T>
    void get_data(std::vector<T>& data, int managed_buffer_start_index, int compute_buffer_start_index, int count) {
        if (!is_valid()) 
            throw std::runtime_error("Attempted to read from an invalid or released buffer.");

        if (compute_buffer_start_index < 0 || compute_buffer_start_index + count > m_count) 
            throw std::out_of_range("Compute buffer range out of bounds.");

        if (managed_buffer_start_index < 0 || managed_buffer_start_index + count > static_cast<int>(data.size()))
            throw std::out_of_range("Managed array range out of bounds.");

        GLenum target = resolve_target(m_target);
        glBindBuffer(target, m_buffer_id);

        std::vector<T> temp(count);
        glGetBufferSubData(
            target,
            static_cast<GLintptr>(compute_buffer_start_index) * m_stride,
            static_cast<GLsizeiptr>(count) * m_stride,
            temp.data()
        );

        glBindBuffer(target, 0);

        std::copy(temp.begin(), temp.end(), data.begin() + managed_buffer_start_index);
    }

    template <typename T> 
    void set_data(const std::vector<T>& data) {
        if (static_cast<GLsizeiptr>(data.size() * sizeof(T)) > static_cast<GLsizeiptr>(m_count) * m_stride) 
            throw std::out_of_range("Data size exceeds buffer capacity.");

        GLenum target = resolve_target(m_target);
        glBindBuffer(target, m_buffer_id);
        glBufferSubData(target, 0, static_cast<GLsizeiptr>(data.size() * sizeof(T)), data.data());
        glBindBuffer(target, 0);
    }

    void release() {
        if (m_buffer_id && glIsBuffer(m_buffer_id)) {
            glDeleteBuffers(1, &m_buffer_id);
            m_buffer_id = 0;
        }
    }

    void set_counter_value(uint32_t counter_value) {
        if (has_target(m_target, Target::Append) && has_target(m_target, Target::Counter)) {
            throw std::runtime_error("Buffer does not support counter operations.");
        }

        std::cerr << "[GraphicsBuffer::set_counter_value]: not implimented yet." << "\n";
        // glBindBuffer(GL_ATOMIC_COUNTER_BUFFER, m_buffer_id);
        // glBufferSubData(GL_ATOMIC_COUNTER_BUFFER, 0, sizeof(uint32_t), &counter_value);
        // glBindBuffer(GL_ATOMIC_COUNTER_BUFFER, 0)
    }

    void* get_native_buffer_ptr() const {
        return reinterpret_cast<void*>(static_cast<uintptr_t>(m_buffer_id));
    }

public:
    static void copy_count(const GraphicsBuffer& src, GraphicsBuffer& dst, int dst_offset_bytes);

public:
    GraphicsBufferHandle buffer_handle() const {
        return GraphicsBufferHandle(m_buffer_id);
    }

    int count() const { return m_count; }
    void name(const std::string& name) { m_name = name; }
    int stride() const { return m_stride; }
    Target target() { return m_target; }
    UsageFlags usage_flags() { return m_usage_flags; }

private:
    GLuint m_buffer_id = 0;
    int m_count;
    int m_stride;
    Target m_target;
    UsageFlags m_usage_flags;
    std::string m_name;

    void* m_mapped_ptr = nullptr;
    GLenum m_mapped_target = 0;

private:
    GLenum resolve_target(Target target_mask) const {
        // priority order
        if (has_target(target_mask, Target::Vertex)) return GL_ARRAY_BUFFER;
        if (has_target(target_mask, Target::Index)) return GL_ELEMENT_ARRAY_BUFFER;
        if (has_target(target_mask, Target::Constant)) return GL_UNIFORM_BUFFER;
        // if (has_target(target_mask, Target::Structured) || has_target(target_mask, Target::Raw)) return GL_SHADER_STORAGE_BUFFER;
        // if (has_target(target_mask, Target::IndirectArguments)) return GL_DRAW_INDIRECT_BUFFER;
        // if (has_target(target_mask, Target::Counter) || has_target(target_mask, Target::Append)) return GL_ATOMIC_COUNTER_BUFFER;
        if (has_target(target_mask, Target::CopySource)) return GL_COPY_READ_BUFFER;
        if (has_target(target_mask, Target::CopyDestination)) return GL_COPY_WRITE_BUFFER;
        // default fallback
        return GL_ARRAY_BUFFER;
    }

    void move_from(GraphicsBuffer&& other) noexcept {
        m_buffer_id = other.m_buffer_id;
        m_count = other.m_count;
        m_stride = other.m_stride;
        m_target = other.m_target;
        m_usage_flags = other.m_usage_flags;
        m_name = std::move(other.m_name);
        m_mapped_ptr = other.m_mapped_ptr;
        m_mapped_target = other.m_mapped_target;

        other.m_buffer_id = 0;
        other.m_mapped_ptr = nullptr;
        other.m_mapped_target = 0;
    }
};

inline GraphicsBuffer::Target operator|(GraphicsBuffer::Target a, GraphicsBuffer::Target b) {
    using U = std::underlying_type_t<GraphicsBuffer::Target>;
    return static_cast<GraphicsBuffer::Target>(static_cast<U>(a) | static_cast<U>(b));
}
inline GraphicsBuffer::Target operator&(GraphicsBuffer::Target a, GraphicsBuffer::Target b) {
    using U = std::underlying_type_t<GraphicsBuffer::Target>;
    return static_cast<GraphicsBuffer::Target>(static_cast<U>(a) & static_cast<U>(b));
}
inline GraphicsBuffer::Target& operator|=(GraphicsBuffer::Target& a, GraphicsBuffer::Target b) {
    a = a | b;
    return a;
}
inline bool has_target(GraphicsBuffer::Target mask, GraphicsBuffer::Target flag) {
    using U = std::underlying_type_t<GraphicsBuffer::Target>;
    return (static_cast<int>(mask) & static_cast<int>(flag)) != 0;
}



class BufferPair {
public:
    BufferPair(const std::vector<uint8_t>& cpu_buffer, GraphicsBuffer& gpu_buffer) : m_cpu_buffer(cpu_buffer), m_gpu_buffer(std::move(gpu_buffer)), m_dirty(true) {
        // validate the buffers;
    }

    void upload_to_gpu() {
        if (!m_dirty) return;

        // look at graphics buffer stuff and figure it out.
    }

    void download_from_gpu();

    // need methods to write to/from the gpu_buffer.
    // update m_dirty accordingly

    std::vector<uint8_t> cpu_buffer() const noexcept { return m_cpu_buffer; }
    GraphicsBuffer& gpu_buffer() const noexcept { return m_gpu_buffer; }

private:
    std::vector<uint8_t> m_cpu_buffer;
    GraphicsBuffer m_gpu_buffer;
    bool m_dirty;
};





#endif /* GRAPHICS_BUFFER_HPP */