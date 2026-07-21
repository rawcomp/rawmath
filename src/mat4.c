#include <math.h>
#include <rawmath/common.h>
#include <rawmath/mat4.h>
#include <rawmath/vec3.h>
#include <rawmath/vec4.h>
#include <stdio.h>
#if defined(__SSE__)
#include <xmmintrin.h>
#endif

void mat4_identity(mat4_t *dest)
{
    *dest = (mat4_t){0};

    dest->m[MAT_IDX(0, 0)] = 1.0f;
    dest->m[MAT_IDX(1, 1)] = 1.0f;
    dest->m[MAT_IDX(2, 2)] = 1.0f;
    dest->m[MAT_IDX(3, 3)] = 1.0f;
}
void mat4_mul(mat4_t *dest, const mat4_t *a, const mat4_t *b)
{
    mat4_t temp;
#if defined(__SSE__)
    __m128 a_col0 = _mm_loadu_ps(&a->m[0]);
    __m128 a_col1 = _mm_loadu_ps(&a->m[4]);
    __m128 a_col2 = _mm_loadu_ps(&a->m[8]);
    __m128 a_col3 = _mm_loadu_ps(&a->m[12]);

    for (int j = 0; j < 4; j++)
    {
        __m128 b0 = _mm_set1_ps(b->m[MAT_IDX(0, j)]);
        __m128 b1 = _mm_set1_ps(b->m[MAT_IDX(1, j)]);
        __m128 b2 = _mm_set1_ps(b->m[MAT_IDX(2, j)]);
        __m128 b3 = _mm_set1_ps(b->m[MAT_IDX(3, j)]);

        __m128 col = _mm_add_ps(_mm_add_ps(_mm_mul_ps(a_col0, b0), _mm_mul_ps(a_col1, b1)),
                                _mm_add_ps(_mm_mul_ps(a_col2, b2), _mm_mul_ps(a_col3, b3)));
        _mm_storeu_ps(&temp.m[MAT_IDX(0, j)], col);
    }
#else
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
        {
            float sum = 0.0f;
            for (int k = 0; k < 4; k++)
                sum += a->m[MAT_IDX(i, k)] * b->m[MAT_IDX(k, j)];
            temp.m[MAT_IDX(i, j)] = sum;
        }
#endif
    *dest = temp;
}

void mat4_add(mat4_t *dest, const mat4_t *a, const mat4_t *b)
{
#if defined(__SSE__)
    for (int i = 0; i < 16; i += 4)
    {
        __m128 av = _mm_loadu_ps(&a->m[i]);
        __m128 bv = _mm_loadu_ps(&b->m[i]);
        _mm_storeu_ps(&dest->m[i], _mm_add_ps(av, bv));
    }
#else
    for (int i = 0; i < 16; ++i)
        dest->m[i] = a->m[i] + b->m[i];
#endif
}

void mat4_sub(mat4_t *dest, const mat4_t *a, const mat4_t *b)
{
    for (int i = 0; i < 16; ++i)
        dest->m[i] = a->m[i] - b->m[i];
}

void mat4_transpose(mat4_t *restrict dest, const mat4_t *restrict a)
{
    mat4_t temp;
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            temp.m[MAT_IDX(i, j)] = a->m[MAT_IDX(j, i)];
        }
    }
    *dest = temp;
}

int mat4_inverse(mat4_t *dest, const mat4_t *src)
{
    float s0 = src->m[MAT_IDX(0, 0)] * src->m[MAT_IDX(1, 1)] - src->m[MAT_IDX(1, 0)] * src->m[MAT_IDX(0, 1)];
    float s1 = src->m[MAT_IDX(0, 0)] * src->m[MAT_IDX(1, 2)] - src->m[MAT_IDX(1, 0)] * src->m[MAT_IDX(0, 2)];
    float s2 = src->m[MAT_IDX(0, 0)] * src->m[MAT_IDX(1, 3)] - src->m[MAT_IDX(1, 0)] * src->m[MAT_IDX(0, 3)];
    float s3 = src->m[MAT_IDX(0, 1)] * src->m[MAT_IDX(1, 2)] - src->m[MAT_IDX(1, 1)] * src->m[MAT_IDX(0, 2)];
    float s4 = src->m[MAT_IDX(0, 1)] * src->m[MAT_IDX(1, 3)] - src->m[MAT_IDX(1, 1)] * src->m[MAT_IDX(0, 3)];
    float s5 = src->m[MAT_IDX(0, 2)] * src->m[MAT_IDX(1, 3)] - src->m[MAT_IDX(1, 2)] * src->m[MAT_IDX(0, 3)];

    float c5 = src->m[MAT_IDX(2, 2)] * src->m[MAT_IDX(3, 3)] - src->m[MAT_IDX(3, 2)] * src->m[MAT_IDX(2, 3)];
    float c4 = src->m[MAT_IDX(2, 1)] * src->m[MAT_IDX(3, 3)] - src->m[MAT_IDX(3, 1)] * src->m[MAT_IDX(2, 3)];
    float c3 = src->m[MAT_IDX(2, 1)] * src->m[MAT_IDX(3, 2)] - src->m[MAT_IDX(3, 1)] * src->m[MAT_IDX(2, 2)];
    float c2 = src->m[MAT_IDX(2, 0)] * src->m[MAT_IDX(3, 3)] - src->m[MAT_IDX(3, 0)] * src->m[MAT_IDX(2, 3)];
    float c1 = src->m[MAT_IDX(2, 0)] * src->m[MAT_IDX(3, 2)] - src->m[MAT_IDX(3, 0)] * src->m[MAT_IDX(2, 2)];
    float c0 = src->m[MAT_IDX(2, 0)] * src->m[MAT_IDX(3, 1)] - src->m[MAT_IDX(3, 0)] * src->m[MAT_IDX(2, 1)];

    float det = s0 * c5 - s1 * c4 + s2 * c3 + s3 * c2 - s4 * c1 + s5 * c0;

    if (fabsf(det) <= RM_EPSILON)
    {
        return 0;
    }

    float inv_det = 1.0f / det;
    mat4_t res;
    res.m[MAT_IDX(0, 0)] =
        (src->m[MAT_IDX(1, 1)] * c5 - src->m[MAT_IDX(1, 2)] * c4 + src->m[MAT_IDX(1, 3)] * c3) * inv_det;
    res.m[MAT_IDX(0, 1)] =
        (-src->m[MAT_IDX(0, 1)] * c5 + src->m[MAT_IDX(0, 2)] * c4 - src->m[MAT_IDX(0, 3)] * c3) * inv_det;
    res.m[MAT_IDX(0, 2)] =
        (src->m[MAT_IDX(3, 1)] * s5 - src->m[MAT_IDX(3, 2)] * s4 + src->m[MAT_IDX(3, 3)] * s3) * inv_det;
    res.m[MAT_IDX(0, 3)] =
        (-src->m[MAT_IDX(2, 1)] * s5 + src->m[MAT_IDX(2, 2)] * s4 - src->m[MAT_IDX(2, 3)] * s3) * inv_det;

    res.m[MAT_IDX(1, 0)] =
        (-src->m[MAT_IDX(1, 0)] * c5 + src->m[MAT_IDX(1, 2)] * c2 - src->m[MAT_IDX(1, 3)] * c1) * inv_det;
    res.m[MAT_IDX(1, 1)] =
        (src->m[MAT_IDX(0, 0)] * c5 - src->m[MAT_IDX(0, 2)] * c2 + src->m[MAT_IDX(0, 3)] * c1) * inv_det;
    res.m[MAT_IDX(1, 2)] =
        (-src->m[MAT_IDX(3, 0)] * s5 + src->m[MAT_IDX(3, 2)] * s2 - src->m[MAT_IDX(3, 3)] * s1) * inv_det;
    res.m[MAT_IDX(1, 3)] =
        (src->m[MAT_IDX(2, 0)] * s5 - src->m[MAT_IDX(2, 2)] * s2 + src->m[MAT_IDX(2, 3)] * s1) * inv_det;

    res.m[MAT_IDX(2, 0)] =
        (src->m[MAT_IDX(1, 0)] * c4 - src->m[MAT_IDX(1, 1)] * c2 + src->m[MAT_IDX(1, 3)] * c0) * inv_det;
    res.m[MAT_IDX(2, 1)] =
        (-src->m[MAT_IDX(0, 0)] * c4 + src->m[MAT_IDX(0, 1)] * c2 - src->m[MAT_IDX(0, 3)] * c0) * inv_det;
    res.m[MAT_IDX(2, 2)] =
        (src->m[MAT_IDX(3, 0)] * s4 - src->m[MAT_IDX(3, 1)] * s2 + src->m[MAT_IDX(3, 3)] * s0) * inv_det;
    res.m[MAT_IDX(2, 3)] =
        (-src->m[MAT_IDX(2, 0)] * s4 + src->m[MAT_IDX(2, 1)] * s2 - src->m[MAT_IDX(2, 3)] * s0) * inv_det;

    res.m[MAT_IDX(3, 0)] =
        (-src->m[MAT_IDX(1, 0)] * c3 + src->m[MAT_IDX(1, 1)] * c1 - src->m[MAT_IDX(1, 2)] * c0) * inv_det;
    res.m[MAT_IDX(3, 1)] =
        (src->m[MAT_IDX(0, 0)] * c3 - src->m[MAT_IDX(0, 1)] * c1 + src->m[MAT_IDX(0, 2)] * c0) * inv_det;
    res.m[MAT_IDX(3, 2)] =
        (-src->m[MAT_IDX(3, 0)] * s3 + src->m[MAT_IDX(3, 1)] * s1 - src->m[MAT_IDX(3, 2)] * s0) * inv_det;
    res.m[MAT_IDX(3, 3)] =
        (src->m[MAT_IDX(2, 0)] * s3 - src->m[MAT_IDX(2, 1)] * s1 + src->m[MAT_IDX(2, 2)] * s0) * inv_det;

    *dest = res;
    return 1;
}

void mat4_scale(mat4_t *dest, const mat4_t *a, float sx, float sy, float sz)
{
    if (dest != a)
    {
        *dest = *a;
    }

    for (int i = 0; i < 4; i++)
    {
        dest->m[MAT_IDX(i, 0)] = a->m[MAT_IDX(i, 0)] * sx;
        dest->m[MAT_IDX(i, 1)] = a->m[MAT_IDX(i, 1)] * sy;
        dest->m[MAT_IDX(i, 2)] = a->m[MAT_IDX(i, 2)] * sz;
    }
}

void mat4_translate(mat4_t *dest, const mat4_t *a, float tx, float ty, float tz)
{
    if (dest != a)
    {
        *dest = *a;
    }

    dest->m[MAT_IDX(0, 3)] =
        a->m[MAT_IDX(0, 0)] * tx + a->m[MAT_IDX(0, 1)] * ty + a->m[MAT_IDX(0, 2)] * tz + a->m[MAT_IDX(0, 3)];
    dest->m[MAT_IDX(1, 3)] =
        a->m[MAT_IDX(1, 0)] * tx + a->m[MAT_IDX(1, 1)] * ty + a->m[MAT_IDX(1, 2)] * tz + a->m[MAT_IDX(1, 3)];
    dest->m[MAT_IDX(2, 3)] =
        a->m[MAT_IDX(2, 0)] * tx + a->m[MAT_IDX(2, 1)] * ty + a->m[MAT_IDX(2, 2)] * tz + a->m[MAT_IDX(2, 3)];
    dest->m[MAT_IDX(3, 3)] =
        a->m[MAT_IDX(3, 0)] * tx + a->m[MAT_IDX(3, 1)] * ty + a->m[MAT_IDX(3, 2)] * tz + a->m[MAT_IDX(3, 3)];
}

void mat4_rotate(mat4_t *dest, const mat4_t *a, vec3_t axis, float angle_rad)
{
    vec3_normalize(&axis);

    float c = cosf(angle_rad);
    float s = sinf(angle_rad);
    float t = 1.0f - c;

    float x = axis.x;
    float y = axis.y;
    float z = axis.z;

    mat4_t mat;

    mat4_identity(&mat);
    // Formula do rodrigues
    mat.m[MAT_IDX(0, 0)] = t * x * x + c;
    mat.m[MAT_IDX(0, 1)] = t * x * y - s * z;
    mat.m[MAT_IDX(0, 2)] = t * x * z + s * y;
    mat.m[MAT_IDX(1, 0)] = t * x * y + s * z;
    mat.m[MAT_IDX(1, 1)] = t * y * y + c;
    mat.m[MAT_IDX(1, 2)] = t * y * z - s * x;
    mat.m[MAT_IDX(2, 0)] = t * x * z - s * y;
    mat.m[MAT_IDX(2, 1)] = t * y * z + s * x;
    mat.m[MAT_IDX(2, 2)] = t * z * z + c;

    mat4_mul(dest, a, &mat);
}

int mat4_perspective(mat4_t *dest, float fov_y_rad, float aspect, float near, float far)
{
    if (fov_y_rad <= 0.0f || fov_y_rad >= RM_PI || aspect <= 0.0f || near <= 0.0f || far <= near)
    {
        return 0;
    }

    float t = tanf(fov_y_rad / 2);
    float top = near * t;
    float right = top * aspect;

    float far_sub_near = 1.0f / (far - near);

    *dest = (mat4_t){0};

    dest->m[MAT_IDX(0, 0)] = near / right;
    dest->m[MAT_IDX(1, 1)] = near / top;
    dest->m[MAT_IDX(2, 2)] = -(far + near) * far_sub_near;
    dest->m[MAT_IDX(2, 3)] = -(2 * far * near) * far_sub_near;
    dest->m[MAT_IDX(3, 2)] = -1.0f;

    return 1;
}

int mat4_look_at(mat4_t *dest, vec3_t eye, vec3_t center, vec3_t up)
{
    vec3_t F = vec3_sub(center, eye);
    if (vec3_magnitude_sq(F) <= (RM_EPSILON * RM_EPSILON))
    {
        return 0;
    }

    vec3_normalize(&F);

    vec3_t R = vec3_cross_product(F, up);
    if (vec3_magnitude_sq(R) <= (RM_EPSILON * RM_EPSILON))
    {
        return 0;
    }

    vec3_normalize(&R);
    vec3_t U = vec3_cross_product(R, F);

    dest->m[MAT_IDX(0, 0)] = R.x;
    dest->m[MAT_IDX(0, 1)] = R.y;
    dest->m[MAT_IDX(0, 2)] = R.z;
    dest->m[MAT_IDX(0, 3)] = -vec3_dot_product(R, eye);
    dest->m[MAT_IDX(1, 0)] = U.x;
    dest->m[MAT_IDX(1, 1)] = U.y;
    dest->m[MAT_IDX(1, 2)] = U.z;
    dest->m[MAT_IDX(1, 3)] = -vec3_dot_product(U, eye);
    dest->m[MAT_IDX(2, 0)] = -F.x;
    dest->m[MAT_IDX(2, 1)] = -F.y;
    dest->m[MAT_IDX(2, 2)] = -F.z;
    dest->m[MAT_IDX(2, 3)] = vec3_dot_product(F, eye);
    dest->m[MAT_IDX(3, 0)] = 0;
    dest->m[MAT_IDX(3, 1)] = 0;
    dest->m[MAT_IDX(3, 2)] = 0;
    dest->m[MAT_IDX(3, 3)] = 1.0f;
    return 1;
}

vec4_t mat4_mul_vec4(const mat4_t *m, vec4_t v)
{
    vec4_t res;
    res.x =
        m->m[MAT_IDX(0, 0)] * v.x + m->m[MAT_IDX(0, 1)] * v.y + m->m[MAT_IDX(0, 2)] * v.z + m->m[MAT_IDX(0, 3)] * v.w;
    res.y =
        m->m[MAT_IDX(1, 0)] * v.x + m->m[MAT_IDX(1, 1)] * v.y + m->m[MAT_IDX(1, 2)] * v.z + m->m[MAT_IDX(1, 3)] * v.w;
    res.z =
        m->m[MAT_IDX(2, 0)] * v.x + m->m[MAT_IDX(2, 1)] * v.y + m->m[MAT_IDX(2, 2)] * v.z + m->m[MAT_IDX(2, 3)] * v.w;
    res.w =
        m->m[MAT_IDX(3, 0)] * v.x + m->m[MAT_IDX(3, 1)] * v.y + m->m[MAT_IDX(3, 2)] * v.z + m->m[MAT_IDX(3, 3)] * v.w;
    return res;
}

void mat4_print(const mat4_t *mat, const char *txt)
{
    printf("%s:\n", txt);
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
            printf("%8.2f", (double)mat->m[MAT_IDX(i, j)]);
        printf("\n");
    }
    printf("\n");
}
