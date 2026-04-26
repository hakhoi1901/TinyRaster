#ifndef MATH_3D_H
#define MATH_3D_H

#include <cmath>

struct vec3 { float x, y, z; };
struct vec4 { float x, y, z, w; };

struct color_rgb { float r, g, b; };
struct vertex_out { vec4 pos; color_rgb col; };

vec3 vec_sub(const vec3& a, const vec3& b);
vec3 vec_add(const vec3& a, const vec3& b);
vec3 vec_cross(const vec3& a, const vec3& b);
float vec_dot(const vec3& a, const vec3& b);
vec3 vec_normalize(const vec3& v);

vec4 mat4_mul_vec4(float m[4][4], const vec4& v);

float lerp(float a, float b, float t);
color_rgb lerp_color(color_rgb a, color_rgb b, float t);

#endif
