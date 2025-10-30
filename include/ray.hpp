#ifndef RAY_HPP
#define RAY_HPP

#include <glm/glm.hpp>
#include <glm/gtx/norm.hpp>
#include <string>
#include <iostream>
#include <cmath>

struct Ray {
public:
    Ray(glm::vec3 origin, glm::vec3 direction) : m_origin(origin), m_direction(glm::normalize(direction)) {}

    glm::vec3 get_point(float distance) const {
        glm::vec3 scaled_direction = distance * m_direction;
        return scaled_direction + m_origin;
    }

    std::string to_string() const {  
        return  "Origin: (" + 
                std::to_string(m_origin.x) + ", " +
                std::to_string(m_origin.y) + ", " +
                std::to_string(m_origin.z) + "), Dir: (" + 
                std::to_string(m_direction.x) + ", " + 
                std::to_string(m_direction.y) + ", " + 
                std::to_string(m_direction.z) + ")"; 
    }

    const glm::vec3& origin() const noexcept { return m_origin; }
    void origin(const glm::vec3& origin) noexcept { m_origin = origin; }

    const glm::vec3& direction() const noexcept { return m_direction; }
    void direction(const glm::vec3& direction ) noexcept { m_direction = glm::normalize(direction); }

private:
    glm::vec3 m_origin;
    glm::vec3 m_direction;
};

std::ostream& operator<<(std::ostream& os, const Ray& ray) {
    os << ray.to_string();
    return os;
}

#endif /* RAY_HPP */