#include "private.h"

#include <ryolib/math/math.h>
#include <ryolibc/math.h>

namespace {
    ryo::Vector3 toCpp(RyoVector3 v) {
        return ryo::Vector3{v.x, v.y, v.z};
    }

    RyoVector3 toC(const ryo::Vector3& v) {
        return RyoVector3{v.x, v.y, v.m_z};
    }

    ryo::Vector2 toCpp(RyoVector2 v) {
        return ryo::Vector2{v.x, v.y};
    }

    RyoVector2 toC(const ryo::Vector2& v) {
        return RyoVector2{v.x, v.y};
    }

    ryo::Matrix4 toCpp(RyoMatrix4 m) {
        ryo::Matrix4 result;
        for (int i = 0; i < 16; ++i)
            result.m_m[i] = m.m[i];
        return result;
    }

    RyoMatrix4 toC(const ryo::Matrix4& m) {
        RyoMatrix4 result;
        for (int i = 0; i < 16; ++i)
            result.m[i] = m.m_m[i];
        return result;
    }
}

extern "C" {
    RyoVector3 ryo_vector3_init(void) {
        return toC(ryo::Vector3());
    }

    RyoVector3 ryo_vector3_add(RyoVector3 a, RyoVector3 b) {
        return toC(toCpp(a) + toCpp(b));
    }

    RyoVector3 ryo_vector3_sub(RyoVector3 a, RyoVector3 b) {
        return toC(toCpp(a) - toCpp(b));
    }

    RyoVector3 ryo_vector3_mul(RyoVector3 v, float scalar) {
        return toC(toCpp(v) * scalar);
    }

    RyoVector3 ryo_vector3_div(RyoVector3 v, float scalar) {
        return toC(toCpp(v) / scalar);
    }

    RyoVector3 ryo_vector3_norm(RyoVector3 v) {
        return toC(toCpp(v).normalized());
    }

    float ryo_vector3_dot(RyoVector3 a, RyoVector3 b) {
        return toCpp(a).dot(toCpp(b));
    }

    float ryo_vector3_len(RyoVector3 v) {
        return toCpp(v).length();
    }

    float ryo_vector3_len_sqr(RyoVector3 v) {
        return toCpp(v).lengthSquared();
    }

    RyoVector2 ryo_vector2_init(void) {
        return toC(ryo::Vector2());
    }

    RyoVector2 ryo_vector2_add(RyoVector2 a, RyoVector2 b) {
        return toC(toCpp(a) + toCpp(b));
    }

    RyoVector2 ryo_vector2_sub(RyoVector2 a, RyoVector2 b) {
        return toC(toCpp(a) - toCpp(b));
    }

    RyoVector2 ryo_vector2_mul(RyoVector2 v, float scalar) {
        return toC(toCpp(v) * scalar);
    }

    RyoVector2 ryo_vector2_div(RyoVector2 v, float scalar) {
        return toC(toCpp(v) / scalar);
    }

    RyoMatrix4 ryo_matrix4_init(void) {
        return toC(ryo::Matrix4());
    }

    RyoMatrix4 ryo_matrix4_perspective(float fovY, float aspect, float nearPlane, float farPlane) {
        return toC(ryo::Matrix4::perspective(fovY, aspect, nearPlane, farPlane));
    }

    RyoMatrix4 ryo_matrix4_orthographic(float left, float right, float bottom, float top, float nearPlane, float farPlane) {
        return toC(ryo::Matrix4::orthographic(left, right, bottom, top, nearPlane, farPlane));
    }

    RyoMatrix4 ryo_matrix4_look_at(RyoVector3 eye, RyoVector3 target, RyoVector3 up) {
        return toC(ryo::Matrix4::lookAt(toCpp(eye), toCpp(target), toCpp(up)));
    }

    RyoMatrix4 ryo_matrix4_translation(float x, float y, float z) {
        return toC(ryo::Matrix4::translation(x, y, z));
    }

    RyoMatrix4 ryo_matrix4_scaling(float x, float y, float z) {
        return toC(ryo::Matrix4::scaling(x, y, z));
    }

    RyoMatrix4 ryo_matrix4_rotation(float x, float y, float z) {
        return toC(ryo::Matrix4::rotation(x, y, z));
    }

    RyoMatrix4 ryo_matrix4_mul(RyoMatrix4 a, RyoMatrix4 b) {
        return toC(toCpp(a) * toCpp(b));
    }

    RyoMatrix4 ryo_matrix4_inv(RyoMatrix4 m) {
        return toC(toCpp(m).inverse());
    }

    RyoMatrix4 ryo_matrix4_transpose(RyoMatrix4 m) {
        return toC(toCpp(m).transpose());
    }
}
