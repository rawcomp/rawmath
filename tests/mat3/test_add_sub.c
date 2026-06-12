#include <assert.h>
#include <math.h>
#include <rawmath/mat3.h>
#include <stdio.h>

int main(void)
{
    mat3_t a, b, res;
    for (int i = 0; i < 9; i++)
    {
        a.m[i] = (float)(i + 1);
        b.m[i] = (float)((i + 1) * 2);
    }

    mat3_add(&res, &a, &b);
    for (int i = 0; i < 9; i++)
    {
        assert(fabsf(res.m[i] - (a.m[i] + b.m[i])) < 1e-6f);
    }

    mat3_sub(&res, &b, &a);
    for (int i = 0; i < 9; i++)
    {
        assert(fabsf(res.m[i] - a.m[i]) < 1e-6f);
    }

    printf("mat3_add_sub test passed!\n");
    return 0;
}
