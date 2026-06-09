#pragma once

#define VEC2_ZERO (vec2_t){0.0f, 0.0f}
#define VEC2_ONE (vec2_t){1.0f, 1.0f}
#define VEC2_UP (vec2_t){0.0f, 1.0f}
#define VEC2_DOWN (vec2_t){0.0f, -1.0f}
#define VEC2_LEFT (vec2_t){-1.0f, 0.0f}
#define VEC2_RIGHT (vec2_t){1.0f, 0.0f}

typedef struct vec2
{

    float x;
    float y;

} vec2_t;

vec2_t vec2_create(float x, float y);
vec2_t vec2_from_scalar(float s);
vec2_t vec2_add(const vec2_t a, const vec2_t b);
vec2_t vec2_sub(const vec2_t a, const vec2_t b);
vec2_t vec2_mul(const vec2_t a, const vec2_t b);
float vec2_dot_product(const vec2_t a, const vec2_t b);
float vec2_magnitude(const vec2_t a);
float vec2_magnitude_sq(const vec2_t a);
int vec2_equals(const vec2_t a, const vec2_t b);
void vec2_print(const vec2_t v, const char *txt);
void vec2_scale(float scalar, vec2_t *v);
void vec2_negate(vec2_t *v);
void vec2_reflect(vec2_t *r, const vec2_t a, const vec2_t b);
int vec2_normalize(vec2_t *v);
vec2_t vec2_lerp(const vec2_t a, const vec2_t b, float t);
