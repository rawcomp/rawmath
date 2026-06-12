#include <assert.h>
#include <math.h>
#include <rawmath/mat3.h>
#include <stdio.h>

int main(void)
{
    mat3_t mat;
    mat3_identity(&mat);

    assert(fabsf(mat.m[MAT3_IDX(0, 0)] - 1.0f) < 1e-6f);
    assert(fabsf(mat.m[MAT3_IDX(1, 1)] - 1.0f) < 1e-6f);
    assert(fabsf(mat.m[MAT3_IDX(2, 2)] - 1.0f) < 1e-6f);

    assert(fabsf(mat.m[MAT3_IDX(0, 1)] - 0.0f) < 1e-6f);
    assert(fabsf(mat.m[MAT3_IDX(0, 2)] - 0.0f) < 1e-6f);
    assert(fabsf(mat.m[MAT3_IDX(1, 0)] - 0.0f) < 1e-6f);
    assert(fabsf(mat.m[MAT3_IDX(1, 2)] - 0.0f) < 1e-6f);
    assert(fabsf(mat.m[MAT3_IDX(2, 0)] - 0.0f) < 1e-6f);
    assert(fabsf(mat.m[MAT3_IDX(2, 1)] - 0.0f) < 1e-6f);

    printf("mat3_identity test passed!\n");
    return 0;
}
