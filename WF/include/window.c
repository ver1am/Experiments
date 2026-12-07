#include "window.h"

#include "OpenGL.h"

#ifdef WIN32

LRESULT CALLBACK WindowProc(WindowHandle hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_LBUTTONDOWN: { // Нажатие левой кнопки мыши
            int xPos = LOWORD(lParam);
            int yPos = HIWORD(lParam);

            RECT rect;
            GetClientRect(hwnd, &rect); // Получаем размеры клиентской области
            int windowWidth = rect.right - rect.left;   // Ширина (rect.left всегда 0)
            int windowHeight = rect.bottom - rect.top;  // Высота (rect.top всегда 0)

            if (windowWidth > 0 && windowHeight > 0) {
                float ndcX = (2.0f * xPos) / windowWidth - 1.0f;
                float ndcY = 1.0f - (2.0f * yPos) / windowHeight;
                printf("NDC: %f | %f\n",ndcX,ndcY);
                useronclick((ClickInfo){
                    .pos = {.x = xPos,.y = yPos},
                    .NDC = {.x = ndcX,.y = ndcY}
                });

                // printf("Edge:%f\n",EdgeSign((Vec2){.x = ndcX,.y = ndcY},(Vec2){.x = 0.0f,.y = 0.5f},(Vec2){.x = 0.5f, .y = -0.5f}));
            }

            printf("Pos: %d | %d\n",xPos,yPos);

            break;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

WindowHandle CreateWindowC(WindowConfig config) {
    // Получаем hInstance самостоятельно, без WinMain!
    HINSTANCE hInstance = GetModuleHandleA(NULL);

    WNDCLASSA wc = {0};
    wc.style         = CS_OWNDC;
    wc.lpfnWndProc   = WindowProc;
    wc.hInstance     = hInstance;
    wc.lpszClassName = config.className; // Используем имя класса из настроек
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    RegisterClassA(&wc);

    // DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    // if (config.resizable) {
    //     style |= WS_THICKFRAME | WS_MAXIMIZEBOX;
    // }
    // DWORD style = WS_OVERLAPPEDWINDOW;

    WindowHandle hwnd = CreateWindowExA(
        0,
        config.className,
        config.title,     // Используем заголовок из настроек
        config.style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        config.width,     // Используем ширину из настроек
        config.height,    // Используем высоту из настроек
        NULL, NULL, hInstance, NULL
    );

    if (hwnd) {
        ShowWindow(hwnd, SW_SHOW); // Показываем окно без nCmdShow из WinMain
    }
    return hwnd;
}

void WindowRun(HDC hdc) {
    MSG msg = {0};
    bool running = true;
    while (running) {
        while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) running = false;
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
        userrun(hdc);
    }
}

#endif