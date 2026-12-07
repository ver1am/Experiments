#pragma once

#ifdef WIN32
#include <windows.h>
#include "stdio.h"           // For printf
typedef HWND WindowHandle;
typedef HANDLE FileHandle;

#include "OpenGL.h"
#endif

typedef struct {
    const char* title;
    const char* className;
    int width;
    int height;
    DWORD style;
} WindowConfig;

typedef struct {
    Vec2 pos;
    Vec2 NDC;
} ClickInfo;

WindowHandle CreateWindowC(WindowConfig config);

void WindowRun(HDC);

WindowHandle userinit();
void userinit_opengl();
void userrun(HDC);
void useronclick(ClickInfo);
void userend();