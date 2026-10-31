#pragma once

#include <windows.h>

extern float yaw;
extern float pitch;
extern bool mouselocked;

struct window_sizes {
    int width;
    int height;
};

struct WindowContext {
    HWND hwnd;
    HDC hdc;
    HGLRC hglrc;
};

window_sizes rect_ww(HWND hwnd);

bool InitWindow(HINSTANCE hInstance, int width, int height, const char* title, WindowContext& outContext);

void CleanupWindow(WindowContext& context);