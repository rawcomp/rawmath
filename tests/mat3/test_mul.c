#include <assert.h>
#include <math.h>
#include <rawmath/mat3.h>
#include <stdio.h>

int main(void)
{
    mat3_t a, b, res;
    mat3_identity(&a);
    mat3_identity(&b);

    // Identity * Identity = Identity
    mat3_mul(&res, &a, &b);
    for (int i = 0; i < 9; i++)
    {
        assert(fabsf(res.m[i] - a.m[i]) < 1e-6f);
    }

    // Manual mul test
    // [1 2 3]   [9 8 7]
    // [4 5 6] * [6 5 4]
    // [7 8 9]   [3 2 1]

    // Column major:
    // a = {1, 4, 7, 2, 5, 8, 3, 6, 9}
    // b = {9, 6, 3, 8, 5, 2, 7, 4, 1}

    a.m[0] = 1;
    a.m[1] = 4;
    a.m[2] = 7;
    a.m[3] = 2;
    a.m[4] = 5;
    a.m[5] = 8;
    a.m[6] = 3;
    a.m[7] = 6;
    a.m[8] = 9;

    b.m[0] = 9;
    b.m[1] = 6;
    b.m[2] = 3;
    b.m[3] = 8;
    b.m[4] = 5;
    b.m[5] = 2;
    b.m[6] = 7;
    b.m[7] = 4;
    b.m[8] = 1;

    mat3_mul(&res, &a, &b);

    // Row 0: 1*9 + 2*6 + 3*3 = 9 + 12 + 9 = 30
    // Row 0, Col 1: 1*8 + 2*5 + 3*2 = 8 + 10 + 6 = 24
    // Row 0, Col 2: 1*7 + 2*4 + 3*1 = 7 + 8 + 3 = 18

    assert(fabsf(res.m[MAT3_IDX(0, 0)] - 30.0f) < 1e-6f);
    assert(fabsf(res.m[MAT3_IDX(0, 1)] - 24.0f) < 1e-6f);
    assert(fabsf(res.m[MAT3_IDX(0, 2)] - 18.0f) < 1e-6f);

    printf("mat3_mul test passed!\n");
    return 0;
}
