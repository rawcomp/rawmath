#include <assert.h>
#include <math.h>
#include <rawmath/mat3.h>
#include <stdio.h>

int main(void)
{
    mat3_t a, inv, res;

    // [1 0 1]
    // [0 2 1]
    // [1 1 1]
    a.m[MAT3_IDX(0, 0)] = 1;
    a.m[MAT3_IDX(0, 1)] = 0;
    a.m[MAT3_IDX(0, 2)] = 1;
    a.m[MAT3_IDX(1, 0)] = 0;
    a.m[MAT3_IDX(1, 1)] = 2;
    a.m[MAT3_IDX(1, 2)] = 1;
    a.m[MAT3_IDX(2, 0)] = 1;
    a.m[MAT3_IDX(2, 1)] = 1;
    a.m[MAT3_IDX(2, 2)] = 1;

    float det = mat3_det(&a);
    assert(fabsf(det - (-1.0f)) < 1e-6f);

    int success = mat3_inverse(&inv, &a);
    assert(success == 1);

    mat3_mul(&res, &a, &inv);

    mat3_t identity;
    mat3_identity(&identity);
    for (int i = 0; i < 9; i++)
    {
        assert(fabsf(res.m[i] - identity.m[i]) < 1e-5f);
    }

    printf("mat3_inverse test passed!\n");
    return 0;
}
