#ifndef GRAPHICS_PIPELINE_H
#define GRAPHICS_PIPELINE_H

#include "math_3d.h"

#include <cstdint>

typedef void (*PutPixelFunc)(int, int, uint32_t);

void get_view_matrix(const vec3& camera_pos, const vec3& target, const vec3& up, float view_matrix[4][4]);
void get_projection_matrix(float fov_degrees, float aspect_ratio, float z_near, float z_far, float proj_matrix[4][4]);
bool clip_line_z_near(vec4& p1, vec4& p2, float z_near);

void rasterize_triangle(vertex_out v0, vertex_out v1, vertex_out v2, PutPixelFunc put_pixel);

#endif
