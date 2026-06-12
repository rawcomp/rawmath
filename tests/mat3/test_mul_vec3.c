#include <assert.h>
#include <math.h>
#include <rawmath/mat3.h>
#include <rawmath/vec3.h>
#include <stdio.h>

int main(void)
{
    mat3_t m;
    mat3_identity(&m);

    vec3_t v = {1.0f, 2.0f, 3.0f};
    vec3_t res = mat3_mul_vec3(&m, v);

    assert(fabsf(res.x - v.x) < 1e-6f);
    assert(fabsf(res.y - v.y) < 1e-6f);
    assert(fabsf(res.z - v.z) < 1e-6f);

    // [1 2 3]   [1]   [14]
    // [4 5 6] * [2] = [32]
    // [7 8 9]   [3]   [50]
    m.m[MAT3_IDX(0, 0)] = 1;
    m.m[MAT3_IDX(0, 1)] = 2;
    m.m[MAT3_IDX(0, 2)] = 3;
    m.m[MAT3_IDX(1, 0)] = 4;
    m.m[MAT3_IDX(1, 1)] = 5;
    m.m[MAT3_IDX(1, 2)] = 6;
    m.m[MAT3_IDX(2, 0)] = 7;
    m.m[MAT3_IDX(2, 1)] = 8;
    m.m[MAT3_IDX(2, 2)] = 9;

    res = mat3_mul_vec3(&m, v);
    assert(fabsf(res.x - 14.0f) < 1e-6f);
    assert(fabsf(res.y - 32.0f) < 1e-6f);
    assert(fabsf(res.z - 50.0f) < 1e-6f);

    printf("mat3_mul_vec3 test passed!\n");
    return 0;
}
