#include <assert.h>
#include <math.h>
#include <rawmath/common.h>
#include <rawmath/quat.h>
#include <rawmath/vec3.h>
#include <stdio.h>

int main(void)
{
    vec3_t axis = {0.0f, 1.0f, 0.0f};
    float angle = RM_PI / 2.0f; // 90 degrees
    quat_t q = quat_from_axis_angle(axis, angle);

    vec3_t v = {1.0f, 0.0f, 0.0f};
    vec3_t rotated = quat_mul_vec3(q, v);

    assert(fabsf(rotated.y - 0.0f) < RM_EPSILON);

    assert(fabsf(rotated.x - 0.0f) < RM_EPSILON);
    assert(fabsf(rotated.z - (-1.0f)) < RM_EPSILON);

    printf("test_mul_vec3 passed!\n");
    return 0;
}
