#ifndef BOUNDS_HPP
#define BOUNDS_HPP

#include "ray.hpp"

#include <glm/glm.hpp>
#include <iostream>
#include <string>

struct Bounds {
    Bounds() noexcept 
        : m_min(0.0f), m_max(0.0f) {}

    Bounds(glm::vec3 center, glm::vec3 size) noexcept {
        glm::vec half = size * 0.5f;
        m_min = center - half;
        m_max = center + half;
    }

    glm::vec3 closest_point(glm::vec3 point) const noexcept {
        glm::clamp(point, m_min, m_max);
    }

    bool contains(glm::vec3 point) {
        return glm::all(glm::greaterThanEqual(point, m_min)) &&
               glm::all(glm::lessThanEqual(point, m_max));
    }

    void encapsulate(glm::vec3 point) noexcept {
        m_min = glm::min(m_min, point);
        m_max = glm::max(m_max, point);
    }

    void encapsulate(const Bounds& bounds) {
        m_min = glm::min(m_min, bounds.m_min);
        m_max = glm::max(m_max, bounds.m_max);
    }

    void expand(float amount) {
        glm::vec3 delta(amount * 0.5f);
        m_min -= delta;
        m_max += delta;
    }

    void expand(const glm::vec3& amount) {
        glm::vec3 delta = amount * 0.5f;
        m_min -= delta;
        m_max += delta;
    }

    bool intersect_ray(const Ray& ray, float& out_distance) {
        float tmin = -std::numeric_limits<float>::infinity();
        float tmax = std::numeric_limits<float>::infinity();

        glm::vec3 inv_dir = 1.0f / ray.direction();
        glm::vec3 orig = ray.origin();

        for (int i = 0; i < 3; i++) {
            float t1 = (m_min[i] - orig[i]) * inv_dir[i];
            float t2 = (m_max[i] - orig[i]) * inv_dir[i];

            if (t1 > t2) 
                std::swap(t1, t2);

            tmin = std::max(tmin, t1);
            tmax = std::min(tmax, t2);

            if (tmin > tmax)
                return false;
        }

        out_distance = tmin;
        return true;
    }

    bool intersect_ray(const Ray& ray) {
        float _;
        return intersect_ray(ray, _);
    }

    bool intersects(const Bounds& other) const noexcept {
        return (m_min.x <= other.m_max.x && m_max.x >= other.m_min.x) &&
               (m_min.y <= other.m_max.y && m_max.y >= other.m_min.y) &&
               (m_min.z <= other.m_max.z && m_max.z >= other.m_min.z);
    }

    void set_min_max(glm::vec3 min, glm::vec3 max) noexcept {
        m_min = min;
        m_max = max;
    }

    float sqr_distance(glm::vec3 point);

    std::string to_string() const {
        glm::vec3 c = center();
        glm::vec3 e = extents();
        return  "Center: (" + 
                std::to_string(c.x) + ", " +
                std::to_string(c.y) + ", " +
                std::to_string(c.z) + "), Extents: (" +
                std::to_string(e.x) + ", " +
                std::to_string(e.y) + ", " +
                std::to_string(e.z) + ")";
    }


    glm::vec3 center() const noexcept { return (m_min + m_max) / 2.0f; }
    void center(const glm::vec3& center) noexcept {
        glm::vec3 half = extents();
        m_min = center - half;
        m_max = center + half;
    }

    glm::vec3 extents() const noexcept { return (m_max - m_min) / 2.0f; }
    void extents(const glm::vec3& extents) noexcept {
        glm::vec3 c = center();
        m_min = c - extents;
        m_max = c + extents;
    }

    glm::vec3 max() const noexcept { return m_max; }
    void max(const glm::vec3& max) noexcept { m_max = max; }

    glm::vec3 min() const noexcept { return m_min; }
    void min(const glm::vec3& min) noexcept { m_min = min; }

    glm::vec3 size() const noexcept { return (m_max - m_min); }
    void size(const glm::vec3& size) noexcept {
        glm::vec3 c = center();
        glm::vec3 half = size * 0.5f;
        m_min = c - half;
        m_max = c + half;
    }


private: 
    glm::vec3 m_min; 
    glm::vec3 m_max;

};

inline std::ostream& operator<<(std::ostream& os, const Bounds& bounds) {
    os << bounds.to_string();
    return os;
}

#endif /* BOUNDS_HPP */