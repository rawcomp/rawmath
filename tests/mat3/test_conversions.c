#include <assert.h>
#include <math.h>
#include <rawmath/common.h>
#include <rawmath/mat3.h>
#include <rawmath/mat4.h>
#include <rawmath/quat.h>
#include <stdio.h>

int main(void)
{
    // Test mat4 to mat3
    mat4_t m4;
    mat4_identity(&m4);
    m4.m[MAT_IDX(0, 0)] = 1;
    m4.m[MAT_IDX(0, 1)] = 2;
    m4.m[MAT_IDX(0, 2)] = 3;
    m4.m[MAT_IDX(1, 0)] = 4;
    m4.m[MAT_IDX(1, 1)] = 5;
    m4.m[MAT_IDX(1, 2)] = 6;
    m4.m[MAT_IDX(2, 0)] = 7;
    m4.m[MAT_IDX(2, 1)] = 8;
    m4.m[MAT_IDX(2, 2)] = 9;

    mat3_t m3;
    mat3_from_mat4(&m3, &m4);

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            assert(fabsf(m3.m[MAT3_IDX(i, j)] - m4.m[MAT_IDX(i, j)]) < 1e-6f);
        }
    }

    // Test quat to mat3 and back
    quat_t q = quat_from_axis_angle((vec3_t){0, 1, 0}, RM_PI / 2.0f);
    mat3_t mq = quat_to_mat3(q);

    // For 90 deg rotation around Y:
    // [ 0  0  1]
    // [ 0  1  0]
    // [-1  0  0]
    assert(fabsf(mq.m[MAT3_IDX(0, 0)] - 0.0f) < 1e-6f);
    assert(fabsf(mq.m[MAT3_IDX(0, 2)] - 1.0f) < 1e-6f);
    assert(fabsf(mq.m[MAT3_IDX(2, 0)] - (-1.0f)) < 1e-6f);
    assert(fabsf(mq.m[MAT3_IDX(1, 1)] - 1.0f) < 1e-6f);

    quat_t q2 = quat_from_mat3(mq);
    assert(quat_equals(q, q2));

    printf("mat3_conversions test passed!\n");
    return 0;
}
