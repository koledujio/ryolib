#include "private.h"

#include <ryolib/math.h>
#include <ryolibc/math.h>

namespace {
    ryo::Vector3 to_cpp(RyoVector3 v) {
        return ryo::Vector3{v.x, v.y, v.z};
    }

    RyoVector3 to_c(const ryo::Vector3& v) {
        return RyoVector3{v.x, v.y, v.z};
    }

    ryo::Vector2 to_cpp(RyoVector2 v) {
        return ryo::Vector2{v.x, v.y};
    }

    RyoVector2 to_c(const ryo::Vector2& v) {
        return RyoVector2{v.x, v.y};
    }

    ryo::Matrix4 to_cpp(RyoMatrix4 m) {
        ryo::Matrix4 result;
        for (int i = 0; i < 16; ++i)
            result.m[i] = m.m[i];
        return result;
    }

    RyoMatrix4 to_c(const ryo::Matrix4& m) {
        RyoMatrix4 result;
        for (int i = 0; i < 16; ++i)
            result.m[i] = m.m[i];
        return result;
    }
}

extern "C" {
    RyoVector3 ryo_vector3_init(void) {
        return to_c(ryo::Vector3());
    }

    RyoVector3 ryo_vector3_add(RyoVector3 a, RyoVector3 b) {
        return to_c(to_cpp(a) + to_cpp(b));
    }

    RyoVector3 ryo_vector3_sub(RyoVector3 a, RyoVector3 b) {
        return to_c(to_cpp(a) - to_cpp(b));
    }

    RyoVector3 ryo_vector3_mul(RyoVector3 v, float scalar) {
        return to_c(to_cpp(v) * scalar);
    }

    RyoVector3 ryo_vector3_div(RyoVector3 v, float scalar) {
        return to_c(to_cpp(v) / scalar);
    }

    RyoVector3 ryo_vector3_norm(RyoVector3 v) {
        return to_c(to_cpp(v).normalized());
    }

    float ryo_vector3_dot(RyoVector3 a, RyoVector3 b) {
        return to_cpp(a).dot(to_cpp(b));
    }

    float ryo_vector3_len(RyoVector3 v) {
        return to_cpp(v).length();
    }

    float ryo_vector3_len_sqr(RyoVector3 v) {
        return to_cpp(v).length_squared();
    }

    RyoVector2 ryo_vector2_init(void) {
        return to_c(ryo::Vector2());
    }

    RyoVector2 ryo_vector2_add(RyoVector2 a, RyoVector2 b) {
        return to_c(to_cpp(a) + to_cpp(b));
    }

    RyoVector2 ryo_vector2_sub(RyoVector2 a, RyoVector2 b) {
        return to_c(to_cpp(a) - to_cpp(b));
    }

    RyoVector2 ryo_vector2_mul(RyoVector2 v, float scalar) {
        return to_c(to_cpp(v) * scalar);
    }

    RyoVector2 ryo_vector2_div(RyoVector2 v, float scalar) {
        return to_c(to_cpp(v) / scalar);
    }

    RyoMatrix4 ryo_matrix4_init(void) {
        return to_c(ryo::Matrix4());
    }

    RyoMatrix4 ryo_matrix4_perspective(float fovY, float aspect, float nearPlane, float farPlane) {
        return to_c(ryo::Matrix4::perspective(fovY, aspect, nearPlane, farPlane));
    }

    RyoMatrix4 ryo_matrix4_orthographic(float left, float right, float bottom, float top, float nearPlane, float farPlane) {
        return to_c(ryo::Matrix4::orthographic(left, right, bottom, top, nearPlane, farPlane));
    }

    RyoMatrix4 ryo_matrix4_look_at(RyoVector3 eye, RyoVector3 target, RyoVector3 up) {
        return to_c(ryo::Matrix4::look_at(to_cpp(eye), to_cpp(target), to_cpp(up)));
    }

    RyoMatrix4 ryo_matrix4_translation(float x, float y, float z) {
        return to_c(ryo::Matrix4::translation(x, y, z));
    }

    RyoMatrix4 ryo_matrix4_scaling(float x, float y, float z) {
        return to_c(ryo::Matrix4::scaling(x, y, z));
    }

    RyoMatrix4 ryo_matrix4_rotation(float x, float y, float z) {
        return to_c(ryo::Matrix4::rotation(x, y, z));
    }

    RyoMatrix4 ryo_matrix4_mul(RyoMatrix4 a, RyoMatrix4 b) {
        return to_c(to_cpp(a) * to_cpp(b));
    }

    RyoMatrix4 ryo_matrix4_inv(RyoMatrix4 m) {
        return to_c(to_cpp(m).inverse());
    }

    RyoMatrix4 ryo_matrix4_transpose(RyoMatrix4 m) {
        return to_c(to_cpp(m).transpose());
    }
}
