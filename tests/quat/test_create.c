#include <assert.h>
#include <math.h>
#include <rawmath/common.h>
#include <rawmath/quat.h>
#include <stdio.h>

int main(void)
{
    quat_t q = quat_create(1.0f, 2.0f, 3.0f, 4.0f);
    assert(fabsf(q.x - 1.0f) < RM_EPSILON);
    assert(fabsf(q.y - 2.0f) < RM_EPSILON);
    assert(fabsf(q.z - 3.0f) < RM_EPSILON);
    assert(fabsf(q.w - 4.0f) < RM_EPSILON);

    quat_t id = quat_identity();
    assert(fabsf(id.x - 0.0f) < RM_EPSILON);
    assert(fabsf(id.y - 0.0f) < RM_EPSILON);
    assert(fabsf(id.z - 0.0f) < RM_EPSILON);
    assert(fabsf(id.w - 1.0f) < RM_EPSILON);

    printf("test_create passed!\n");
    return 0;
}
