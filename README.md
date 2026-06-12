# rawmath

Lightweight C math lib for 3D graphics, providing `vec3` and `mat4` with
operations with column-major layout (OpenGL-compatible).

## Features

- `vec3` — add, sub, mul, dot, cross, normalize, lerp, reflect, magnitude...
- `mat4` — identity, multiply, transpose, scale, add, sub...
- Column-major memory layout (compatible with `glUniformMatrix4fv`)
- No external dependencies except for `<math.h>`


## Usage

```c
#include <rawmath/mat4.h>
#include <rawmath/vec3.h>

mat4_t model;
mat4_identity(&model);
mat4_scale(&model, &model, 2.0f, 2.0f, 2.0f);
```

## API

### vec2

| Function | Description |
|---|---|
| `vec2_create(x, y)` | Creates a new vec2 |
| `vec2_from_scalar(s)` | Creates a vec2 with both components equal to `s` |
| `vec2_add(a, b)` | Returns a + b |
| `vec2_sub(a, b)` | Returns a - b |
| `vec2_mul(a, b)` | Component-wise multiplication |
| `vec2_dot_product(a, b)` | Dot product |
| `vec2_magnitude(v)` | Returns the length |
| `vec2_magnitude_sq(v)` | Returns squared length |
| `vec2_normalize(v)` | Normalizes in-place |
| `vec2_scale(v, s)` | Scales by scalar `s` |
| `vec2_reflect(r, a, n)` | Reflection (normal `n` is normalized internally) |
| `vec2_lerp(a, b, t)` | Linear interpolation |
| `vec2_clamp_float(v, min, max)` | Clamps each component between `min` and `max` |
| `vec2_equals(a, b)` | Compares vectors within epsilon |
| `vec2_negate(v)` | Negates the vector |
| `vec2_print(txt, v)` | Prints vector values |

### vec3

| Function | Description |
|---|---|
| `vec3_create(x, y, z)` | Creates a new vec3 |
| `vec3_add(a, b)` | Returns a + b |
| `vec3_sub(a, b)` | Returns a - b |
| `vec3_dot_product(a, b)` | Dot product |
| `vec3_cross_product(a, b)` | Cross product |
| `vec3_normalize(v)` | Normalizes in-place |
| `vec3_magnitude(v)` | Returns the length |
| `vec3_lerp(a, b, t)` | Linear interpolation |
| `vec3_reflect(r, a, n)` | Reflection (normal `n` is normalized internally) |

### mat4

| Function | Description |
|---|---|
| `mat4_identity(dest)` | Sets identity matrix |
| `mat4_mul(dest, a, b)` | Matrix multiplication |
| `mat4_mul_vec4(m, v)` | Multiplies a matrix by a vec4 |
| `mat4_scale(dest, a, sx, sy, sz)` | Scale transformation |
| `mat4_transpose(dest, a)` | Transpose |
| `mat4_add(dest, a, b)` | Element-wise addition |
| `mat4_sub(dest, a, b)` | Element-wise subtraction |
| `mat4_translate(dest, a, tx, ty, tz)` | Matrix translation |
| `mat4_rotate(dest, a, axis, angle_rad)` | Matrix rotation |
| `mat4_perspective(dest, fov_y_rad, aspect, near, far)` | Builds perspective projection |
| `mat4_look_at(dest, eye, center, up)` | Builds view matrix |

### mat3

| Function | Description |
|---|---|
| `mat3_identity(dest)` | Sets identity matrix |
| `mat3_mul(dest, a, b)` | Matrix multiplication |
| `mat3_mul_vec3(m, v)` | Multiplies a matrix by a vec3 |
| `mat3_transpose(dest, a)` | Transpose |
| `mat3_add(dest, a, b)` | Element-wise addition |
| `mat3_sub(dest, a, b)` | Element-wise subtraction |
| `mat3_det(m)` | Returns determinant |
| `mat3_inverse(dest, src)` | Matrix inversion |
| `mat3_from_mat4(dest, src)` | Extracts 3x3 from 4x4 matrix |
| `quat_to_mat3(q)` | Converts quaternion to mat3 |
| `quat_from_mat3(m)` | Converts mat3 to quaternion |

## Memory Layout

Matrices are stored in **column-major** order, matching OpenGL convention.

```c
// MAT_IDX macro:
#define MAT_IDX(row, col) ((col) * 4 + (row))
```

## Roadmap

- [x] `vec4` support
- [x] quaternion utilities
- [x] `mat3` support
- [ ] update examples / docs
- [ ] publicar v1.0.0

## License

MIT