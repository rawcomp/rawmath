#include <assert.h>
#include <math.h>
#include <rawmath/mat3.h>
#include <stdio.h>

int main(void)
{
    mat3_t a, res;
    for (int i = 0; i < 9; i++)
    {
        a.m[i] = (float)i;
    }

    mat3_transpose(&res, &a);

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            assert(fabsf(res.m[MAT3_IDX(i, j)] - a.m[MAT3_IDX(j, i)]) < 1e-6f);
        }
    }

    printf("mat3_transpose test passed!\n");
    return 0;
}
