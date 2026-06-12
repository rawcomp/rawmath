#include <assert.h>
#include <math.h>
#include <rawmath/common.h>
#include <rawmath/mat4.h>
#include <rawmath/quat.h>
#include <stdio.h>

int main(void)
{
    vec3_t axis = {1.0f, 2.0f, 3.0f};
    vec3_normalize(&axis);
    float angle = 0.5f;
    quat_t q = quat_from_axis_angle(axis, angle);

    mat4_t m = quat_to_mat4(q);
    quat_t q2 = quat_from_mat4(m);

    // Quaternions q and -q represent the same rotation.
    if (q.w * q2.w < 0)
    {
        q2 = quat_scale(q2, -1.0f);
    }

    assert(quat_equals(q, q2));

    printf("test_to_from_mat4 passed!\n");
    return 0;
}
