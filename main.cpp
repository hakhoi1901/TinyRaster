#include <windows.h>
#include <vector>
#include <cmath>
#include <string>

#include "math_3d.h"
#include "model_loader.h"
#include "graphics_pipeline.h"

// Constants
const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 720;
const float Z_NEAR = 0.1f;
const float Z_FAR = 1000.0f;
const float FOV = 90.0f;

// Global Camera State
vec3 cam_pos = {0.0f, 0.0f, 0.0f};
float cam_yaw = 0.0f; 
float cam_pitch = 0.0f; 

bool running = true;
model_data global_model;
uint32_t framebuffer[SCREEN_WIDTH * SCREEN_HEIGHT];

void clear_framebuffer(uint32_t color) {
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; ++i) {
        framebuffer[i] = color;
    }
}

void put_pixel(int x, int y, uint32_t color) {
    if (x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT) {
        framebuffer[y * SCREEN_WIDTH + x] = color;
    }
}

void draw_line(int x1, int y1, int x2, int y2, uint32_t color) {
    int dx = std::abs(x2 - x1);
    int dy = std::abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (true) {
        put_pixel(x1, y1, color);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 < dx) { err += dx; y1 += sy; }
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
// ... (WindowProc remains same)
    switch (uMsg) {
        case WM_CLOSE: running = false; DestroyWindow(hwnd); return 0;
        case WM_DESTROY: PostQuitMessage(0); return 0;
        case WM_KEYDOWN: if (wParam == VK_ESCAPE) running = false; return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void process_mouse(HWND hwnd) {
    if (GetForegroundWindow() != hwnd) return;
    POINT mouse_pos;
    if (GetCursorPos(&mouse_pos)) {
        ScreenToClient(hwnd, &mouse_pos);
        int centerX = SCREEN_WIDTH / 2;
        int centerY = SCREEN_HEIGHT / 2;
        int dx = mouse_pos.x - centerX;
        int dy = mouse_pos.y - centerY;
        if (dx != 0 || dy != 0) {
            float sensitivity = 0.002f;
            cam_yaw += dx * sensitivity;
            cam_pitch -= dy * sensitivity;
            if (cam_pitch > 1.5f) cam_pitch = 1.5f;
            if (cam_pitch < -1.5f) cam_pitch = -1.5f;
            POINT centerScreen = {centerX, centerY};
            ClientToScreen(hwnd, &centerScreen);
            SetCursorPos(centerScreen.x, centerScreen.y);
        }
    }
}

void process_input() {
    float move_speed = 0.1f;
    float rot_speed = 0.05f;

    if (GetAsyncKeyState(VK_LEFT) & 0x8000) cam_yaw -= rot_speed;
    if (GetAsyncKeyState(VK_RIGHT) & 0x8000) cam_yaw += rot_speed;
    if (GetAsyncKeyState(VK_UP) & 0x8000) cam_pitch += rot_speed;
    if (GetAsyncKeyState(VK_DOWN) & 0x8000) cam_pitch -= rot_speed;
    
    vec3 forward = {
        std::sin(cam_yaw) * std::cos(cam_pitch),
        std::sin(cam_pitch),
        std::cos(cam_yaw) * std::cos(cam_pitch)
    };
    vec3 right = {
        std::cos(cam_yaw),
        0.0f,
        -std::sin(cam_yaw)
    };

    if (GetAsyncKeyState('W') & 0x8000) cam_pos = vec_add(cam_pos, {forward.x * move_speed, forward.y * move_speed, forward.z * move_speed});
    if (GetAsyncKeyState('S') & 0x8000) cam_pos = vec_sub(cam_pos, {forward.x * move_speed, forward.y * move_speed, forward.z * move_speed});
    if (GetAsyncKeyState('A') & 0x8000) cam_pos = vec_sub(cam_pos, {right.x * move_speed, right.y * move_speed, right.z * move_speed});
    if (GetAsyncKeyState('D') & 0x8000) cam_pos = vec_add(cam_pos, {right.x * move_speed, right.y * move_speed, right.z * move_speed});
    if (GetAsyncKeyState(VK_LSHIFT) & 0x8000) cam_pos.y -= move_speed;
    if (GetAsyncKeyState(VK_SPACE) & 0x8000) cam_pos.y += move_speed;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    std::string model_path = "model.txt"; // Mặc định nếu không truyền tham số
    
    if (lpCmdLine != NULL && lpCmdLine[0] != '\0') {
        model_path = lpCmdLine;
        
        // Xóa dấu nháy kép nếu đường dẫn có chứa khoảng trắng và bị terminal tự động bọc lại
        if (model_path.length() >= 2 && model_path.front() == '"' && model_path.back() == '"') {
            model_path = model_path.substr(1, model_path.length() - 2);
        }
    }

    global_model = load_model(model_path.c_str());

    const char CLASS_NAME[]  = "3D_to_2D_Window";
    WNDCLASS wc = { };
    wc.lpfnWndProc   = WindowProc;
    wc.hInstance     = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0, CLASS_NAME, "3D to 2D Software Renderer",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, SCREEN_WIDTH, SCREEN_HEIGHT,
        NULL, NULL, hInstance, NULL
    );

    if (hwnd == NULL) return 0;
    ShowWindow(hwnd, nCmdShow);
    ShowCursor(FALSE);

    HDC hdc = GetDC(hwnd);
    
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
    bmi.bmiHeader.biWidth = SCREEN_WIDTH;
    bmi.bmiHeader.biHeight = -SCREEN_HEIGHT; // Top-down
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    MSG msg = { };
    while (running) {
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        process_input();
        process_mouse(hwnd);

        clear_framebuffer(0x00000000);

        float view_mat[4][4];
        vec3 target = {
            cam_pos.x + std::sin(cam_yaw) * std::cos(cam_pitch),
            cam_pos.y + std::sin(cam_pitch),
            cam_pos.z + std::cos(cam_yaw) * std::cos(cam_pitch)
        };
        get_view_matrix(cam_pos, target, {0.0f, 1.0f, 0.0f}, view_mat);

        float proj_mat[4][4];
        get_projection_matrix(FOV, (float)SCREEN_WIDTH / SCREEN_HEIGHT, Z_NEAR, Z_FAR, proj_mat);

        for (const auto& edge : global_model.edges) {
            vertex_out v1 = global_model.vertices[edge.start_idx];
            vertex_out v2 = global_model.vertices[edge.end_idx];

            vec4 p1 = v1.pos;
            vec4 p2 = v2.pos;

            p1 = mat4_mul_vec4(view_mat, p1);
            p2 = mat4_mul_vec4(view_mat, p2);

            if (!clip_line_z_near(p1, p2, Z_NEAR)) continue;

            p1 = mat4_mul_vec4(proj_mat, p1);
            p2 = mat4_mul_vec4(proj_mat, p2);

            if (p1.w != 0.0f) { p1.x /= p1.w; p1.y /= p1.w; p1.z /= p1.w; }
            if (p2.w != 0.0f) { p2.x /= p2.w; p2.y /= p2.w; p2.z /= p2.w; }

            int x1 = (int)((p1.x + 1.0f) * 0.5f * SCREEN_WIDTH);
            int y1 = (int)((1.0f - p1.y) * 0.5f * SCREEN_HEIGHT);
            int x2 = (int)((p2.x + 1.0f) * 0.5f * SCREEN_WIDTH);
            int y2 = (int)((1.0f - p2.y) * 0.5f * SCREEN_HEIGHT);

            draw_line(x1, y1, x2, y2, 0x0000FF00); // Có thể dùng color của đỉnh để vẽ viền nếu muốn
        }

        for (const auto& face : global_model.faces) {
            vertex_out v0 = global_model.vertices[face.v0];
            vertex_out v1 = global_model.vertices[face.v1];
            vertex_out v2 = global_model.vertices[face.v2];

            // Transform to View Space
            v0.pos = mat4_mul_vec4(view_mat, v0.pos);
            v1.pos = mat4_mul_vec4(view_mat, v1.pos);
            v2.pos = mat4_mul_vec4(view_mat, v2.pos);

            // Simple Z-Cull (Nếu có đỉnh nào nằm sau Camera thì bỏ qua vẽ cả mặt)
            if (v0.pos.z < Z_NEAR || v1.pos.z < Z_NEAR || v2.pos.z < Z_NEAR) continue;

            // Transform to Clip Space
            v0.pos = mat4_mul_vec4(proj_mat, v0.pos);
            v1.pos = mat4_mul_vec4(proj_mat, v1.pos);
            v2.pos = mat4_mul_vec4(proj_mat, v2.pos);

            // Perspective Divide
            if (v0.pos.w != 0.0f) { v0.pos.x /= v0.pos.w; v0.pos.y /= v0.pos.w; v0.pos.z /= v0.pos.w; }
            if (v1.pos.w != 0.0f) { v1.pos.x /= v1.pos.w; v1.pos.y /= v1.pos.w; v1.pos.z /= v1.pos.w; }
            if (v2.pos.w != 0.0f) { v2.pos.x /= v2.pos.w; v2.pos.y /= v2.pos.w; v2.pos.z /= v2.pos.w; }

            // Viewport Transform
            v0.pos.x = (v0.pos.x + 1.0f) * 0.5f * SCREEN_WIDTH;
            v0.pos.y = (1.0f - v0.pos.y) * 0.5f * SCREEN_HEIGHT;
            
            v1.pos.x = (v1.pos.x + 1.0f) * 0.5f * SCREEN_WIDTH;
            v1.pos.y = (1.0f - v1.pos.y) * 0.5f * SCREEN_HEIGHT;

            v2.pos.x = (v2.pos.x + 1.0f) * 0.5f * SCREEN_WIDTH;
            v2.pos.y = (1.0f - v2.pos.y) * 0.5f * SCREEN_HEIGHT;

            rasterize_triangle(v0, v1, v2, put_pixel);
        }

        StretchDIBits(hdc, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, framebuffer, &bmi, DIB_RGB_COLORS, SRCCOPY);
        Sleep(16); 
    }

    ReleaseDC(hwnd, hdc);
    return 0;
}