#include <assert.h>
#include <math.h>
#include <rawmath/mat4.h>
#include <rawmath/vec4.h>
#include <stdio.h>

static int vec4_equals_test(const vec4_t a, const vec4_t b);

static int vec4_equals_test(const vec4_t a, const vec4_t b)
{
    if (fabsf(a.x - b.x) > 1e-5f)
    {
        return 0;
    }
    if (fabsf(a.y - b.y) > 1e-5f)
    {
        return 0;
    }
    if (fabsf(a.z - b.z) > 1e-5f)
    {
        return 0;
    }
    if (fabsf(a.w - b.w) > 1e-5f)
    {
        return 0;
    }
    return 1;
}

int main(void)
{
    printf("---- Executando teste mat4_mul_vec4 ----\n");

    mat4_t identity;
    mat4_identity(&identity);
    vec4_t v = {1.0f, 2.0f, 3.0f, 1.0f};
    vec4_t result = mat4_mul_vec4(&identity, v);
    assert(vec4_equals_test(result, v));
    printf("Test 1 Passed: Identity matrix multiplication\n");

    mat4_t translation;
    mat4_identity(&translation);
    mat4_translate(&translation, &translation, 5.0f, 6.0f, 7.0f);
    vec4_t v_pos = {1.0f, 1.0f, 1.0f, 1.0f};
    vec4_t expected_pos = {6.0f, 7.0f, 8.0f, 1.0f};
    result = mat4_mul_vec4(&translation, v_pos);

    assert(vec4_equals_test(result, expected_pos));
    printf("Test 2 Passed: Translation matrix multiplication\n");

    return 0;
}
