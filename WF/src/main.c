#ifndef WF_NOMAIN

#include "window.h"
#include "OpenGL.h"

int main() {
    WindowHandle handle = userinit();

    InitOpenGL(handle);
    userinit_opengl();

    if (!handle) {
        printf("Failed init Window");
        return -1;
    }

    HDC hdc = GetDC(handle);

    WindowRun(hdc);

    userend();

    return 0;
}

#endif