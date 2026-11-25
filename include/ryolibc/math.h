#ifndef RYOLIBC_MATH_H
#define RYOLIBC_MATH_H

#include "exports.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct RyoVector3 {
    float x;
    float y;
    float z;
} RyoVector3;

typedef struct RyoVector2 {
    float x;
    float y;
} RyoVector2;

typedef struct RyoMatrix4 {
    float m[16];
} RyoMatrix4;

RYOLIBC_API RyoVector3 ryo_vector3_init(void); // { 0, 0, 0 }
RYOLIBC_API RyoVector3 ryo_vector3_add(RyoVector3 a, RyoVector3 b);
RYOLIBC_API RyoVector3 ryo_vector3_sub(RyoVector3 a, RyoVector3 b);
RYOLIBC_API RyoVector3 ryo_vector3_mul(RyoVector3 v, float scalar);
RYOLIBC_API RyoVector3 ryo_vector3_div(RyoVector3 v, float scalar);
RYOLIBC_API RyoVector3 ryo_vector3_norm(RyoVector3 v);
RYOLIBC_API float ryo_vector3_dot(RyoVector3 a, RyoVector3 b);
RYOLIBC_API float ryo_vector3_len(RyoVector3 v);
RYOLIBC_API float ryo_vector3_len_sqr(RyoVector3 v);

RYOLIBC_API RyoVector2 ryo_vector2_init(void); // { 0, 0 }
RYOLIBC_API RyoVector2 ryo_vector2_add(RyoVector2 a, RyoVector2 b);
RYOLIBC_API RyoVector2 ryo_vector2_sub(RyoVector2 a, RyoVector2 b);
RYOLIBC_API RyoVector2 ryo_vector2_mul(RyoVector2 v, float scalar);
RYOLIBC_API RyoVector2 ryo_vector2_div(RyoVector2, float scalar);

RYOLIBC_API RyoMatrix4 ryo_matrix4_init(void); // identity matrix
RYOLIBC_API RyoMatrix4 ryo_matrix4_perspective(float fovY, float aspect, float nearPlane, float farPlane);
RYOLIBC_API RyoMatrix4 ryo_matrix4_orthographic(float left, float right, float bottom, float top, float nearPlane, float farPlane);
RYOLIBC_API RyoMatrix4 ryo_matrix4_look_at(RyoVector3 eye, RyoVector3 target, RyoVector3 up);
RYOLIBC_API RyoMatrix4 ryo_matrix4_translation(float x, float y, float z);
RYOLIBC_API RyoMatrix4 ryo_matrix4_scaling(float x, float y, float z);
RYOLIBC_API RyoMatrix4 ryo_matrix4_rotation(float x, float y, float z);
RYOLIBC_API RyoMatrix4 ryo_matrix4_mul(RyoMatrix4 a, RyoMatrix4 b);
RYOLIBC_API RyoMatrix4 ryo_matrix4_inv(RyoMatrix4 m);
RYOLIBC_API RyoMatrix4 ryo_matrix4_transpose(RyoMatrix4 m);

#ifdef __cplusplus
}
#endif

#endif // RYOLIBC_MATH_H