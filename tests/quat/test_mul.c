#include <assert.h>
#include <math.h>
#include <rawmath/common.h>
#include <rawmath/quat.h>
#include <stdio.h>

int main(void)
{
    quat_t a = quat_create(1.0f, 1.0f, 1.0f, 1.0f);
    quat_t res = quat_mul(a, a);

    assert(fabsf(res.x - 2.0f) < RM_EPSILON);
    assert(fabsf(res.y - 2.0f) < RM_EPSILON);
    assert(fabsf(res.z - 2.0f) < RM_EPSILON);
    assert(fabsf(res.w - (-2.0f)) < RM_EPSILON);

    printf("test_mul passed!\n");
    return 0;
}
