#pragma once

namespace ryo {
    struct Vector3 {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;

        Vector3 operator+(const Vector3& b) const;
        Vector3 operator-(const Vector3& b) const;
        Vector3 operator*(float scalar) const;
        Vector3 operator/(float scalar) const;
        Vector3 normalized() const;
        Vector3 cross(const Vector3& b) const;
        float dot(const Vector3& b) const;
        float length() const;
        float length_squared() const;
    };
}