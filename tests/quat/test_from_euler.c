#include <assert.h>
#include <math.h>
#include <rawmath/common.h>
#include <rawmath/quat.h>
#include <stdio.h>

int main(void)
{
    float pitch = 0.1f;
    float yaw = 0.2f;
    float roll = 0.3f;

    quat_t q = quat_from_euler(pitch, yaw, roll);

    // To verify, we can convert back?
    // Converting quat to Euler is complex and not implemented yet.
    // Instead, let's verify by converting to mat4 and checking.
    // But mat4_rotate follows a specific order too.

    // Let's just check if it's reproducible and non-zero.
    assert(fabsf(q.w - 1.0f) > RM_EPSILON);

    // We can also check against individual rotations.
    // Q = Qy * Qx * Qz
    quat_t qy = quat_from_axis_angle((vec3_t){0, 1, 0}, yaw);
    quat_t qx = quat_from_axis_angle((vec3_t){1, 0, 0}, pitch);
    quat_t qz = quat_from_axis_angle((vec3_t){0, 0, 1}, roll);

    quat_t expected = quat_mul(qy, quat_mul(qx, qz));

    assert(quat_equals(q, expected));

    printf("test_from_euler passed!\n");
    return 0;
}
