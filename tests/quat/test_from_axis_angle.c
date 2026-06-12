#include <assert.h>
#include <math.h>
#include <rawmath/common.h>
#include <rawmath/quat.h>
#include <stdio.h>

int main(void)
{
    vec3_t axis = {0.0f, 1.0f, 0.0f};
    float angle = RM_PI / 2.0f; // 90 degrees
    quat_t q = quat_from_axis_angle(axis, angle);

    // Expected: sin(45) in y, cos(45) in w
    float s = sinf(RM_PI / 4.0f);
    float c = cosf(RM_PI / 4.0f);

    assert(fabsf(q.x - 0.0f) < RM_EPSILON);
    assert(fabsf(q.y - s) < RM_EPSILON);
    assert(fabsf(q.z - 0.0f) < RM_EPSILON);
    assert(fabsf(q.w - c) < RM_EPSILON);

    printf("test_from_axis_angle passed!\n");
    return 0;
}
