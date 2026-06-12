#include <assert.h>
#include <math.h>
#include <rawmath/common.h>
#include <rawmath/quat.h>
#include <stdio.h>

int main(void)
{
    quat_t q1 = quat_identity();
    vec3_t axis = {0.0f, 1.0f, 0.0f};
    quat_t q2 = quat_from_axis_angle(axis, RM_PI / 2.0f);

    quat_t mid = quat_slerp(q1, q2, 0.5f);
    quat_t expected = quat_from_axis_angle(axis, RM_PI / 4.0f);

    assert(quat_equals(mid, expected));

    // Test opposite quaternions (shorter path)
    quat_t q3 = quat_scale(q2, -1.0f);
    quat_t mid2 = quat_slerp(q1, q3, 0.5f);
    assert(quat_equals(mid2, expected));

    printf("test_slerp passed!\n");
    return 0;
}
