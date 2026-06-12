#pragma once

#include <rawmath/mat3.h>
#include <rawmath/mat4.h>
#include <rawmath/vec3.h>

typedef struct quat
{
    float x;
    float y;
    float z;
    float w;
} quat_t;

quat_t quat_create(float x, float y, float z, float w);
quat_t quat_identity(void);
quat_t quat_add(quat_t a, quat_t b);
quat_t quat_sub(quat_t a, quat_t b);
quat_t quat_mul(quat_t a, quat_t b);
quat_t quat_scale(quat_t q, float s);
quat_t quat_conjugate(quat_t q);
float quat_magnitude(quat_t q);
float quat_magnitude_sq(quat_t q);
int quat_normalize(quat_t *q);
quat_t quat_inverse(quat_t q);
float quat_dot_product(quat_t a, quat_t b);
quat_t quat_lerp(quat_t a, quat_t b, float t);
quat_t quat_slerp(quat_t a, quat_t b, float t);
quat_t quat_from_axis_angle(vec3_t axis, float angle_rad);
quat_t quat_from_euler(float pitch, float yaw, float roll);
mat4_t quat_to_mat4(quat_t q);
quat_t quat_from_mat4(mat4_t m);
mat3_t quat_to_mat3(quat_t q);
quat_t quat_from_mat3(mat3_t m);
vec3_t quat_mul_vec3(quat_t q, vec3_t v);
int quat_equals(quat_t a, quat_t b);
void quat_print(quat_t q, const char *txt);
