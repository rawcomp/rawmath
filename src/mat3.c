#include <math.h>
#include <rawmath/common.h>
#include <rawmath/mat3.h>
#include <rawmath/mat4.h>
#include <rawmath/vec3.h>
#include <stdio.h>

void mat3_identity(mat3_t *dest)
{
    *dest = (mat3_t){0};

    dest->m[MAT3_IDX(0, 0)] = 1.0f;
    dest->m[MAT3_IDX(1, 1)] = 1.0f;
    dest->m[MAT3_IDX(2, 2)] = 1.0f;
}

void mat3_mul(mat3_t *dest, const mat3_t *a, const mat3_t *b)
{
    mat3_t temp;
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            float sum = 0.0f;
            for (int k = 0; k < 3; k++)
            {
                sum += a->m[MAT3_IDX(i, k)] * b->m[MAT3_IDX(k, j)];
            }
            temp.m[MAT3_IDX(i, j)] = sum;
        }
    }
    *dest = temp;
}

void mat3_add(mat3_t *dest, const mat3_t *a, const mat3_t *b)
{
    for (int i = 0; i < 9; ++i)
    {
        dest->m[i] = a->m[i] + b->m[i];
    }
}

void mat3_sub(mat3_t *dest, const mat3_t *a, const mat3_t *b)
{
    for (int i = 0; i < 9; ++i)
    {
        dest->m[i] = a->m[i] - b->m[i];
    }
}

void mat3_transpose(mat3_t *restrict dest, const mat3_t *restrict a)
{
    mat3_t temp;
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            temp.m[MAT3_IDX(i, j)] = a->m[MAT3_IDX(j, i)];
        }
    }
    *dest = temp;
}

float mat3_det(const mat3_t *m)
{
    float a = m->m[MAT3_IDX(0, 0)], b = m->m[MAT3_IDX(0, 1)], c = m->m[MAT3_IDX(0, 2)];
    float d = m->m[MAT3_IDX(1, 0)], e = m->m[MAT3_IDX(1, 1)], f = m->m[MAT3_IDX(1, 2)];
    float g = m->m[MAT3_IDX(2, 0)], h = m->m[MAT3_IDX(2, 1)], i = m->m[MAT3_IDX(2, 2)];

    return a * (e * i - f * h) - b * (d * i - f * g) + c * (d * h - e * g);
}

int mat3_inverse(mat3_t *dest, const mat3_t *src)
{
    float det = mat3_det(src);

    if (fabsf(det) <= RM_EPSILON)
    {
        return 0;
    }

    float inv_det = 1.0f / det;

    float a = src->m[MAT3_IDX(0, 0)], b = src->m[MAT3_IDX(0, 1)], c = src->m[MAT3_IDX(0, 2)];
    float d = src->m[MAT3_IDX(1, 0)], e = src->m[MAT3_IDX(1, 1)], f = src->m[MAT3_IDX(1, 2)];
    float g = src->m[MAT3_IDX(2, 0)], h = src->m[MAT3_IDX(2, 1)], i = src->m[MAT3_IDX(2, 2)];

    mat3_t res;
    res.m[MAT3_IDX(0, 0)] = (e * i - f * h) * inv_det;
    res.m[MAT3_IDX(0, 1)] = (c * h - b * i) * inv_det;
    res.m[MAT3_IDX(0, 2)] = (b * f - c * e) * inv_det;

    res.m[MAT3_IDX(1, 0)] = (f * g - d * i) * inv_det;
    res.m[MAT3_IDX(1, 1)] = (a * i - c * g) * inv_det;
    res.m[MAT3_IDX(1, 2)] = (c * d - a * f) * inv_det;

    res.m[MAT3_IDX(2, 0)] = (d * h - e * g) * inv_det;
    res.m[MAT3_IDX(2, 1)] = (g * b - a * h) * inv_det;
    res.m[MAT3_IDX(2, 2)] = (a * e - b * d) * inv_det;

    *dest = res;
    return 1;
}

vec3_t mat3_mul_vec3(const mat3_t *m, vec3_t v)
{
    vec3_t res;
    res.x = m->m[MAT3_IDX(0, 0)] * v.x + m->m[MAT3_IDX(0, 1)] * v.y + m->m[MAT3_IDX(0, 2)] * v.z;
    res.y = m->m[MAT3_IDX(1, 0)] * v.x + m->m[MAT3_IDX(1, 1)] * v.y + m->m[MAT3_IDX(1, 2)] * v.z;
    res.z = m->m[MAT3_IDX(2, 0)] * v.x + m->m[MAT3_IDX(2, 1)] * v.y + m->m[MAT3_IDX(2, 2)] * v.z;
    return res;
}

void mat3_print(const mat3_t *mat, const char *txt)
{
    printf("%s:\n", txt);
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            printf("%8.2f", (double)mat->m[MAT3_IDX(i, j)]);
        }
        printf("\n");
    }
    printf("\n");
}

void mat3_from_mat4(mat3_t *dest, const struct mat4 *src)
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            dest->m[MAT3_IDX(i, j)] = src->m[MAT_IDX(i, j)];
        }
    }
}
