#include "window.h"
#include "render.h" // TODO убрать зависимость
#include "engine.h"

float yaw = -90.0f;
float pitch = 0.0f;
bool mouselocked = false;

typedef HGLRC(WINAPI* PFNWGLCREATECONTEXTATTRIBSARBPROC)(HDC hDC, HGLRC hShareContext, const int* attribList);
#define WGL_CONTEXT_MAJOR_VERSION_ARB             0x2091
#define WGL_CONTEXT_MINOR_VERSION_ARB             0x2092
#define WGL_CONTEXT_PROFILE_MASK_ARB              0x9126
#define WGL_CONTEXT_CORE_PROFILE_BIT_ARB          0x00000001

window_sizes rect_ww(HWND hwnd) {
    RECT rect;
    GetClientRect(hwnd, &rect);
    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;
    if (height == 0) height = 1;
    return (window_sizes){.width = width, .height = height};
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_LBUTTONDOWN: {
        mouselocked = true;
        SetCapture(hwnd);
        ShowCursor(FALSE);
        
        RECT rect;
        GetClientRect(hwnd, &rect);
        POINT center = { (rect.right - rect.left) / 2, (rect.bottom - rect.top) / 2 };
        ClientToScreen(hwnd, &center);
        SetCursorPos(center.x, center.y);
        break;
    }

    case WM_MOUSEMOVE: {
        if (!mouselocked) break;

        window_sizes size = rect_ww(hwnd);
        int centerX = size.width / 2;
        int centerY = size.height / 2;

        int mouseX = LOWORD(lParam);
        int mouseY = HIWORD(lParam);

        int deltaX = mouseX - centerX;
        int deltaY = mouseY - centerY;

        yaw += deltaX * sensitivity;
        pitch -= deltaY * sensitivity;

        if (pitch > 89.0f)  pitch = 89.0f;
        if (pitch < -89.0f) pitch = -89.0f;

        POINT centerPoint = { centerX, centerY };
        ClientToScreen(hwnd, &centerPoint);
        SetCursorPos(centerPoint.x, centerPoint.y);

        break;
    }

    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE) {
            mouselocked = false;
            ReleaseCapture();
            while (ShowCursor(TRUE) < 0);
        }
        break;

    case WM_SIZE:
        wm_size(hwnd, lParam);
        return 0;

    case WM_CLOSE:
        PostQuitMessage(0);
        return 0;

    default:
        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}

bool InitWindow(HINSTANCE hInstance, int width, int height, const char* title, WindowContext& outContext) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "ModernOpenGLClass";
    wc.style = CS_OWNDC;

    if (!RegisterClassA(&wc)) return false;

    outContext.hwnd = CreateWindowExA(
        0, "ModernOpenGLClass", title,
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, width, height,
        NULL, NULL, hInstance, NULL
    );

    if (!outContext.hwnd) return false;
    outContext.hdc = GetDC(outContext.hwnd);

    PIXELFORMATDESCRIPTOR pfd = {};
    pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 24;
    pfd.cDepthBits = 24;
    pfd.iLayerType = PFD_MAIN_PLANE;

    int format = ChoosePixelFormat(outContext.hdc, &pfd);
    SetPixelFormat(outContext.hdc, format, &pfd);

    // 1. Создаем ВРЕМЕННЫЙ контекст, чтобы получить адрес функции wglCreateContextAttribsARB
    HGLRC tempRC = wglCreateContext(outContext.hdc);
    wglMakeCurrent(outContext.hdc, tempRC);

    PFNWGLCREATECONTEXTATTRIBSARBPROC wglCreateContextAttribsARB = 
        (PFNWGLCREATECONTEXTATTRIBSARBPROC)wglGetProcAddress("wglCreateContextAttribsARB");

    wglMakeCurrent(NULL, NULL);
    wglDeleteContext(tempRC);

    if (!wglCreateContextAttribsARB) {
        return false; // Ошибка: видеокарта не поддерживает создание современных контекстов
    }

    // 2. Запрашиваем НАСТОЯЩИЙ OpenGL 3.3 Core Profile
    int attribs[] = {
        WGL_CONTEXT_MAJOR_VERSION_ARB, 3,
        WGL_CONTEXT_MINOR_VERSION_ARB, 3,
        WGL_CONTEXT_PROFILE_MASK_ARB,  WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
        0
    };

    outContext.hglrc = wglCreateContextAttribsARB(outContext.hdc, 0, attribs);
    if (!outContext.hglrc) return false;

    wglMakeCurrent(outContext.hdc, outContext.hglrc);

    // 3. ИНИЦИАЛИЗИРУЕМ GLAD (загружаем современные указатели функций)
    if (!gladLoadGL()) {
        return false;
    }

    return true;
}

void CleanupWindow(WindowContext& context) {
    wglMakeCurrent(NULL, NULL);
    wglDeleteContext(context.hglrc);
    ReleaseDC(context.hwnd, context.hdc);
    DestroyWindow(context.hwnd);
}