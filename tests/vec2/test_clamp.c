#include <assert.h>
#include <math.h>
#include <rawmath/common.h>
#include <rawmath/vec2.h>
#include <stdio.h>

int main(void)
{
    float min = 0.0f;
    float max = 10.0f;

    assert(fabsf(rm_clamp(-5.0f, min, max) - 0.0f) < RM_EPSILON);
    assert(fabsf(rm_clamp(12.0f, min, max) - 10.0f) < RM_EPSILON);
    assert(fabsf(rm_clamp(5.0f, min, max) - 5.0f) < RM_EPSILON);

    printf("clamp_test passed!\n");
    return 0;
}
