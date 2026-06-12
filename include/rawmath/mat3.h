#pragma once
#define MAT3_IDX(row, col) ((col) * 3 + (row))
#include <rawmath/vec3.h>

typedef struct mat3
{
    float m[9];
} mat3_t;

struct mat4;

void mat3_identity(mat3_t *dest);
void mat3_mul(mat3_t *dest, const mat3_t *a, const mat3_t *b);
void mat3_add(mat3_t *dest, const mat3_t *a, const mat3_t *b);
void mat3_sub(mat3_t *dest, const mat3_t *a, const mat3_t *b);
void mat3_transpose(mat3_t *restrict dest, const mat3_t *restrict a);
float mat3_det(const mat3_t *m);
int mat3_inverse(mat3_t *dest, const mat3_t *src);
vec3_t mat3_mul_vec3(const mat3_t *m, vec3_t v);
void mat3_print(const mat3_t *mat, const char *txt);
void mat3_from_mat4(mat3_t *dest, const struct mat4 *src);
