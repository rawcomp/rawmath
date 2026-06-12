#include <assert.h>
#include <math.h>
#include <rawmath/common.h>
#include <rawmath/quat.h>
#include <stdio.h>

int main(void)
{
    quat_t a = quat_create(1.0f, 2.0f, 3.0f, 4.0f);
    quat_t b = quat_create(5.0f, 6.0f, 7.0f, 8.0f);

    quat_t sum = quat_add(a, b);
    assert(fabsf(sum.x - 6.0f) < RM_EPSILON);
    assert(fabsf(sum.y - 8.0f) < RM_EPSILON);
    assert(fabsf(sum.z - 10.0f) < RM_EPSILON);
    assert(fabsf(sum.w - 12.0f) < RM_EPSILON);

    quat_t diff = quat_sub(b, a);
    assert(fabsf(diff.x - 4.0f) < RM_EPSILON);
    assert(fabsf(diff.y - 4.0f) < RM_EPSILON);
    assert(fabsf(diff.z - 4.0f) < RM_EPSILON);
    assert(fabsf(diff.w - 4.0f) < RM_EPSILON);

    printf("test_add_sub passed!\n");
    return 0;
}
