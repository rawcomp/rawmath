#include <assert.h>
#include <math.h>
#include <rawmath/common.h>
#include <rawmath/quat.h>
#include <stdio.h>

int main(void)
{
    quat_t q = quat_create(1.0f, 1.0f, 1.0f, 1.0f);
    int res = quat_normalize(&q);
    assert(res == 1);
    float mag = quat_magnitude(q);
    assert(fabsf(mag - 1.0f) < RM_EPSILON);
    assert(fabsf(q.x - 0.5f) < RM_EPSILON);
    assert(fabsf(q.y - 0.5f) < RM_EPSILON);
    assert(fabsf(q.z - 0.5f) < RM_EPSILON);
    assert(fabsf(q.w - 0.5f) < RM_EPSILON);

    quat_t zero = quat_create(0, 0, 0, 0);
    res = quat_normalize(&zero);
    assert(res == 0);

    printf("test_normalize passed!\n");
    return 0;
}
