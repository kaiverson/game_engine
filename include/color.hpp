#pragma once

#include <glm/glm.hpp>

#include <algorithm>

class Color {
public:
    glm::vec4 value_;

    Color(float r, float g, float b, float a) : value_(r, g, b, a) {}
    Color(const glm::vec4& value) : value_(value) {}

    static Color black()   { return Color(0, 0, 0, 1); }
    static Color blue()    { return Color(0, 0, 1, 1); }
    static Color clear()   { return Color(0, 0, 0, 0); }
    static Color cyan()    { return Color(0, 1, 1, 1); }
    static Color gray()    { return Color(0.5f, 0.5f, 0.5f, 1); }
    static Color green()   { return Color(0, 1, 0, 1); }
    static Color grey()    { return gray(); } // alias
    static Color magenta() { return Color(1, 0, 1, 1); }
    static Color red()     { return Color(1, 0, 0, 1); }
    static Color white()   { return Color(1, 1, 1, 1); }
    static Color yellow()  { return Color(1, 0.92f, 0.016f, 1); }

    float r() const { return value_.r; }
    float g() const { return value_.g; }
    float b() const { return value_.b; }
    float a() const { return value_.a; }

    Color operator+(const Color& other) { return Color(value_ + other.value_); }
    Color operator-(const Color& other) { return Color(value_ - other.value_); }
    Color operator*(const Color& other) { return Color(value_ * other.value_); }
    Color operator/(const Color& other) { return Color(value_ / other.value_); }
};