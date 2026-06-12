#include <math.h>
#include <rawmath/common.h>
#include <rawmath/quat.h>
#include <stdio.h>

quat_t quat_create(float x, float y, float z, float w)
{
    quat_t q = {x, y, z, w};
    return q;
}

quat_t quat_identity(void)
{
    return quat_create(0.0f, 0.0f, 0.0f, 1.0f);
}

quat_t quat_add(quat_t a, quat_t b)
{
    return quat_create(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w);
}

quat_t quat_sub(quat_t a, quat_t b)
{
    return quat_create(a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w);
}

quat_t quat_mul(quat_t a, quat_t b)
{
    quat_t q;
    q.x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
    q.y = a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z;
    q.z = a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x;
    q.w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    return q;
}

quat_t quat_scale(quat_t q, float s)
{
    return quat_create(q.x * s, q.y * s, q.z * s, q.w * s);
}

quat_t quat_conjugate(quat_t q)
{
    return quat_create(-q.x, -q.y, -q.z, q.w);
}

float quat_magnitude(quat_t q)
{
    return sqrtf(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
}

float quat_magnitude_sq(quat_t q)
{
    return q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
}

int quat_normalize(quat_t *q)
{
    float mag = quat_magnitude(*q);
    if (mag > RM_EPSILON)
    {
        float inv_mag = 1.0f / mag;
        q->x *= inv_mag;
        q->y *= inv_mag;
        q->z *= inv_mag;
        q->w *= inv_mag;
        return 1;
    }
    return 0;
}

quat_t quat_inverse(quat_t q)
{
    float mag_sq = quat_magnitude_sq(q);
    if (mag_sq > RM_EPSILON)
    {
        quat_t conj = quat_conjugate(q);
        return quat_scale(conj, 1.0f / mag_sq);
    }
    return quat_identity();
}

float quat_dot_product(quat_t a, quat_t b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

quat_t quat_lerp(quat_t a, quat_t b, float t)
{
    quat_t res = quat_add(quat_scale(a, 1.0f - t), quat_scale(b, t));
    quat_normalize(&res);
    return res;
}

quat_t quat_slerp(quat_t a, quat_t b, float t)
{
    float dot = quat_dot_product(a, b);

    if (dot < 0.0f)
    {
        b = quat_scale(b, -1.0f);
        dot = -dot;
    }

    if (dot > 0.9995f)
    {
        return quat_lerp(a, b, t);
    }

    float theta_0 = acosf(dot);
    float theta = theta_0 * t;
    float sin_theta = sinf(theta);
    float sin_theta_0 = sinf(theta_0);

    float s0 = cosf(theta) - dot * sin_theta / sin_theta_0;
    float s1 = sin_theta / sin_theta_0;

    return quat_add(quat_scale(a, s0), quat_scale(b, s1));
}

quat_t quat_from_axis_angle(vec3_t axis, float angle_rad)
{
    if (vec3_normalize(&axis) == 0)
    {
        return quat_identity();
    }
    float half_angle = angle_rad * 0.5f;
    float s = sinf(half_angle);
    return quat_create(axis.x * s, axis.y * s, axis.z * s, cosf(half_angle));
}

quat_t quat_from_euler(float pitch, float yaw, float roll)
{
    // Order: Yaw (Y), then Pitch (X), then Roll (Z). Q = Qy * Qx * Qz
    float cy = cosf(yaw * 0.5f);
    float sy = sinf(yaw * 0.5f);
    float cp = cosf(pitch * 0.5f);
    float sp = sinf(pitch * 0.5f);
    float cr = cosf(roll * 0.5f);
    float sr = sinf(roll * 0.5f);

    quat_t q;
    q.x = cy * sp * cr + sy * cp * sr;
    q.y = sy * cp * cr - cy * sp * sr;
    q.z = cy * cp * sr - sy * sp * cr;
    q.w = cy * cp * cr + sy * sp * sr;

    return q;
}

mat4_t quat_to_mat4(quat_t q)
{
    mat4_t m;
    mat4_identity(&m);

    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.x * q.y;
    float xz = q.x * q.z;
    float yz = q.y * q.z;
    float wx = q.w * q.x;
    float wy = q.w * q.y;
    float wz = q.w * q.z;

    m.m[MAT_IDX(0, 0)] = 1.0f - 2.0f * (yy + zz);
    m.m[MAT_IDX(0, 1)] = 2.0f * (xy - wz);
    m.m[MAT_IDX(0, 2)] = 2.0f * (xz + wy);

    m.m[MAT_IDX(1, 0)] = 2.0f * (xy + wz);
    m.m[MAT_IDX(1, 1)] = 1.0f - 2.0f * (xx + zz);
    m.m[MAT_IDX(1, 2)] = 2.0f * (yz - wx);

    m.m[MAT_IDX(2, 0)] = 2.0f * (xz - wy);
    m.m[MAT_IDX(2, 1)] = 2.0f * (yz + wx);
    m.m[MAT_IDX(2, 2)] = 1.0f - 2.0f * (xx + yy);

    return m;
}

quat_t quat_from_mat4(mat4_t m)
{
    float tr = m.m[MAT_IDX(0, 0)] + m.m[MAT_IDX(1, 1)] + m.m[MAT_IDX(2, 2)];
    quat_t q;

    if (tr > 0)
    {
        float s = sqrtf(tr + 1.0f) * 2.0f;
        q.w = 0.25f * s;
        q.x = (m.m[MAT_IDX(2, 1)] - m.m[MAT_IDX(1, 2)]) / s;
        q.y = (m.m[MAT_IDX(0, 2)] - m.m[MAT_IDX(2, 0)]) / s;
        q.z = (m.m[MAT_IDX(1, 0)] - m.m[MAT_IDX(0, 1)]) / s;
    }
    else if ((m.m[MAT_IDX(0, 0)] > m.m[MAT_IDX(1, 1)]) && (m.m[MAT_IDX(0, 0)] > m.m[MAT_IDX(2, 2)]))
    {
        float s = sqrtf(1.0f + m.m[MAT_IDX(0, 0)] - m.m[MAT_IDX(1, 1)] - m.m[MAT_IDX(2, 2)]) * 2.0f;
        q.w = (m.m[MAT_IDX(2, 1)] - m.m[MAT_IDX(1, 2)]) / s;
        q.x = 0.25f * s;
        q.y = (m.m[MAT_IDX(0, 1)] + m.m[MAT_IDX(1, 0)]) / s;
        q.z = (m.m[MAT_IDX(0, 2)] + m.m[MAT_IDX(2, 0)]) / s;
    }
    else if (m.m[MAT_IDX(1, 1)] > m.m[MAT_IDX(2, 2)])
    {
        float s = sqrtf(1.0f + m.m[MAT_IDX(1, 1)] - m.m[MAT_IDX(0, 0)] - m.m[MAT_IDX(2, 2)]) * 2.0f;
        q.w = (m.m[MAT_IDX(0, 2)] - m.m[MAT_IDX(2, 0)]) / s;
        q.x = (m.m[MAT_IDX(0, 1)] + m.m[MAT_IDX(1, 0)]) / s;
        q.y = 0.25f * s;
        q.z = (m.m[MAT_IDX(1, 2)] + m.m[MAT_IDX(2, 1)]) / s;
    }
    else
    {
        float s = sqrtf(1.0f + m.m[MAT_IDX(2, 2)] - m.m[MAT_IDX(0, 0)] - m.m[MAT_IDX(1, 1)]) * 2.0f;
        q.w = (m.m[MAT_IDX(1, 0)] - m.m[MAT_IDX(0, 1)]) / s;
        q.x = (m.m[MAT_IDX(0, 2)] + m.m[MAT_IDX(2, 0)]) / s;
        q.y = (m.m[MAT_IDX(1, 2)] + m.m[MAT_IDX(2, 1)]) / s;
        q.z = 0.25f * s;
    }
    return q;
}

mat3_t quat_to_mat3(quat_t q)
{
    mat3_t m;

    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.x * q.y;
    float xz = q.x * q.z;
    float yz = q.y * q.z;
    float wx = q.w * q.x;
    float wy = q.w * q.y;
    float wz = q.w * q.z;

    m.m[MAT3_IDX(0, 0)] = 1.0f - 2.0f * (yy + zz);
    m.m[MAT3_IDX(0, 1)] = 2.0f * (xy - wz);
    m.m[MAT3_IDX(0, 2)] = 2.0f * (xz + wy);

    m.m[MAT3_IDX(1, 0)] = 2.0f * (xy + wz);
    m.m[MAT3_IDX(1, 1)] = 1.0f - 2.0f * (xx + zz);
    m.m[MAT3_IDX(1, 2)] = 2.0f * (yz - wx);

    m.m[MAT3_IDX(2, 0)] = 2.0f * (xz - wy);
    m.m[MAT3_IDX(2, 1)] = 2.0f * (yz + wx);
    m.m[MAT3_IDX(2, 2)] = 1.0f - 2.0f * (xx + yy);

    return m;
}

quat_t quat_from_mat3(mat3_t m)
{
    float tr = m.m[MAT3_IDX(0, 0)] + m.m[MAT3_IDX(1, 1)] + m.m[MAT3_IDX(2, 2)];
    quat_t q;

    if (tr > 0)
    {
        float s = sqrtf(tr + 1.0f) * 2.0f;
        q.w = 0.25f * s;
        q.x = (m.m[MAT3_IDX(2, 1)] - m.m[MAT3_IDX(1, 2)]) / s;
        q.y = (m.m[MAT3_IDX(0, 2)] - m.m[MAT3_IDX(2, 0)]) / s;
        q.z = (m.m[MAT3_IDX(1, 0)] - m.m[MAT3_IDX(0, 1)]) / s;
    }
    else if ((m.m[MAT3_IDX(0, 0)] > m.m[MAT3_IDX(1, 1)]) && (m.m[MAT3_IDX(0, 0)] > m.m[MAT3_IDX(2, 2)]))
    {
        float s = sqrtf(1.0f + m.m[MAT3_IDX(0, 0)] - m.m[MAT3_IDX(1, 1)] - m.m[MAT3_IDX(2, 2)]) * 2.0f;
        q.w = (m.m[MAT3_IDX(2, 1)] - m.m[MAT3_IDX(1, 2)]) / s;
        q.x = 0.25f * s;
        q.y = (m.m[MAT3_IDX(0, 1)] + m.m[MAT3_IDX(1, 0)]) / s;
        q.z = (m.m[MAT3_IDX(0, 2)] + m.m[MAT3_IDX(2, 0)]) / s;
    }
    else if (m.m[MAT3_IDX(1, 1)] > m.m[MAT3_IDX(2, 2)])
    {
        float s = sqrtf(1.0f + m.m[MAT3_IDX(1, 1)] - m.m[MAT3_IDX(0, 0)] - m.m[MAT3_IDX(2, 2)]) * 2.0f;
        q.w = (m.m[MAT3_IDX(0, 2)] - m.m[MAT3_IDX(2, 0)]) / s;
        q.x = (m.m[MAT3_IDX(0, 1)] + m.m[MAT3_IDX(1, 0)]) / s;
        q.y = 0.25f * s;
        q.z = (m.m[MAT3_IDX(1, 2)] + m.m[MAT3_IDX(2, 1)]) / s;
    }
    else
    {
        float s = sqrtf(1.0f + m.m[MAT3_IDX(2, 2)] - m.m[MAT3_IDX(0, 0)] - m.m[MAT3_IDX(1, 1)]) * 2.0f;
        q.w = (m.m[MAT3_IDX(1, 0)] - m.m[MAT3_IDX(0, 1)]) / s;
        q.x = (m.m[MAT3_IDX(0, 2)] + m.m[MAT3_IDX(2, 0)]) / s;
        q.y = (m.m[MAT3_IDX(1, 2)] + m.m[MAT3_IDX(2, 1)]) / s;
        q.z = 0.25f * s;
    }
    return q;
}

vec3_t quat_mul_vec3(quat_t q, vec3_t v)
{
    vec3_t q_xyz = {q.x, q.y, q.z};
    vec3_t t = vec3_cross_product(q_xyz, v);
    vec3_scale(2.0f, &t);

    vec3_t cross_qt = vec3_cross_product(q_xyz, t);
    vec3_t w_t = t;
    vec3_scale(q.w, &w_t);

    return vec3_add(v, vec3_add(w_t, cross_qt));
}

int quat_equals(quat_t a, quat_t b)
{
    return (fabsf(a.x - b.x) < RM_EPSILON && fabsf(a.y - b.y) < RM_EPSILON && fabsf(a.z - b.z) < RM_EPSILON &&
            fabsf(a.w - b.w) < RM_EPSILON);
}

void quat_print(quat_t q, const char *txt)
{
    printf("%s: (%.2f, %.2f, %.2f, %.2f)\n", txt, (double)q.x, (double)q.y, (double)q.z, (double)q.w);
}
