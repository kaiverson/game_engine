#ifndef GRAPHICS_BUFFER_HANDLE_HPP
#define GRAPHICS_BUFFER_HANDLE_HPP

#include <cinttypes>

struct GraphicsBufferHandle {
    GraphicsBufferHandle() : m_value(0) {}
    explicit GraphicsBufferHandle(uint32_t value) : m_value(value) {}

public: 
    // Not correct. Compares sort order, not m_value
    int compare_to(const GraphicsBufferHandle& other) const {
        if (m_value < other.m_value) return -1;
        if (m_value > other.m_value) return 1;
        return 0;
    }

    bool equals(const GraphicsBufferHandle& other) {
        return m_value == other.m_value;
    }

public: 
    uint32_t value() const { return m_value; }
    void value(uint32_t value) {m_value = value; }

private:
    uint32_t m_value;
};

#endif /* GRAPHICS_BUFFER_HANDLE_HPP */