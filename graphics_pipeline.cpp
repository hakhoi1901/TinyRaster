#include "graphics_pipeline.h"

void get_view_matrix(const vec3& camera_pos, const vec3& target, const vec3& up, float view_matrix[4][4]) {
    vec3 f = vec_normalize(vec_sub(target, camera_pos));
    vec3 r = vec_normalize(vec_cross(up, f));
    vec3 u = vec_cross(f, r);

    view_matrix[0][0] = r.x;  view_matrix[0][1] = r.y;  view_matrix[0][2] = r.z;  view_matrix[0][3] = -vec_dot(r, camera_pos);
    view_matrix[1][0] = u.x;  view_matrix[1][1] = u.y;  view_matrix[1][2] = u.z;  view_matrix[1][3] = -vec_dot(u, camera_pos);
    view_matrix[2][0] = f.x;  view_matrix[2][1] = f.y;  view_matrix[2][2] = f.z;  view_matrix[2][3] = -vec_dot(f, camera_pos);
    view_matrix[3][0] = 0.0f; view_matrix[3][1] = 0.0f; view_matrix[3][2] = 0.0f; view_matrix[3][3] = 1.0f;
}

void get_projection_matrix(float fov_degrees, float aspect_ratio, float z_near, float z_far, float proj_matrix[4][4]) {
    float fov_rad = fov_degrees * 3.14159265359f / 180.0f;
    float f = 1.0f / std::tan(fov_rad / 2.0f);
    
    for(int i=0; i<4; ++i) for(int j=0; j<4; ++j) proj_matrix[i][j] = 0.0f;
    
    proj_matrix[0][0] = f / aspect_ratio;
    proj_matrix[1][1] = f;
    proj_matrix[2][2] = (z_far + z_near) / (z_far - z_near);
    proj_matrix[2][3] = -(2.0f * z_far * z_near) / (z_far - z_near);
    proj_matrix[3][2] = 1.0f;
}

bool clip_line_z_near(vec4& p1, vec4& p2, float z_near) {
    if (p1.z < z_near && p2.z < z_near) return false;
    
    if (p1.z < z_near) {
        float t = (z_near - p1.z) / (p2.z - p1.z);
        p1.x = p1.x + t * (p2.x - p1.x);
        p1.y = p1.y + t * (p2.y - p1.y);
        p1.z = z_near;
    } else if (p2.z < z_near) {
        float t = (z_near - p2.z) / (p1.z - p2.z);
        p2.x = p2.x + t * (p1.x - p2.x);
        p2.y = p2.y + t * (p1.y - p2.y);
        p2.z = z_near;
    }
    return true;
}

void draw_scanline(int y, vertex_out v_left, vertex_out v_right, PutPixelFunc put_pixel) {
    int x_start = (int)std::ceil(v_left.pos.x);
    int x_end = (int)std::ceil(v_right.pos.x);
    float width = v_right.pos.x - v_left.pos.x;
    
    for (int x = x_start; x < x_end; ++x) {
        float t = (width > 0) ? (float)(x - v_left.pos.x) / width : 0;
        color_rgb color = lerp_color(v_left.col, v_right.col, t);
        uint32_t c = (255 << 24) | ((int)(color.r * 255) << 16) | ((int)(color.g * 255) << 8) | (int)(color.b * 255);
        put_pixel(x, y, c);
    }
}

void rasterize_triangle(vertex_out v0, vertex_out v1, vertex_out v2, PutPixelFunc put_pixel) {
    // Sort vertices by Y
    if (v1.pos.y < v0.pos.y) { vertex_out tmp = v0; v0 = v1; v1 = tmp; }
    if (v2.pos.y < v0.pos.y) { vertex_out tmp = v0; v0 = v2; v2 = tmp; }
    if (v2.pos.y < v1.pos.y) { vertex_out tmp = v1; v1 = v2; v2 = tmp; }

    if (v0.pos.y == v2.pos.y) return; // Degenerate

    // Split triangle
    float t_split = (v1.pos.y - v0.pos.y) / (v2.pos.y - v0.pos.y);
    vertex_out v_split = {
        {lerp(v0.pos.x, v2.pos.x, t_split), v1.pos.y, lerp(v0.pos.z, v2.pos.z, t_split), lerp(v0.pos.w, v2.pos.w, t_split)},
        lerp_color(v0.col, v2.col, t_split)
    };

    // Flat-bottom (v0 to v1,v_split)
    float dy_bottom = v1.pos.y - v0.pos.y;
    if (dy_bottom > 0) {
        for (int y = (int)std::ceil(v0.pos.y); y < (int)std::ceil(v1.pos.y); ++y) {
            float weight = (y - v0.pos.y) / dy_bottom;
            vertex_out left = { {lerp(v0.pos.x, v1.pos.x, weight), (float)y, 0, 1}, lerp_color(v0.col, v1.col, weight) };
            vertex_out right = { {lerp(v0.pos.x, v_split.pos.x, weight), (float)y, 0, 1}, lerp_color(v0.col, v_split.col, weight) };
            if (left.pos.x > right.pos.x) { vertex_out tmp = left; left = right; right = tmp; }
            draw_scanline(y, left, right, put_pixel);
        }
    }

    // Flat-top (v1,v_split to v2)
    float dy_top = v2.pos.y - v1.pos.y;
    if (dy_top > 0) {
        for (int y = (int)std::ceil(v1.pos.y); y < (int)std::ceil(v2.pos.y); ++y) {
            float weight = (y - v1.pos.y) / dy_top;
            vertex_out left = { {lerp(v1.pos.x, v2.pos.x, weight), (float)y, 0, 1}, lerp_color(v1.col, v2.col, weight) };
            vertex_out right = { {lerp(v_split.pos.x, v2.pos.x, weight), (float)y, 0, 1}, lerp_color(v_split.col, v2.col, weight) };
            if (left.pos.x > right.pos.x) { vertex_out tmp = left; left = right; right = tmp; }
            draw_scanline(y, left, right, put_pixel);
        }
    }
}
