#include <windows.h>
#include <math.h>
#include "window.h"
#include "render.h"
#include "engine.h"

#include "math3d.h"
#include "shader.cpp"

// Вершинный шейдер с поддержкой 3D матриц
const char* vertexShaderSource = R"(
    #version 330 core
    layout (location = 0) in vec3 aPos;
    uniform mat4 uMVP;
    void main()
    {
        gl_Position = uMVP * vec4(aPos, 1.0);
    }
)";

const char* fragmentShaderSource = R"(
    #version 330 core
    out vec4 FragColor;
    uniform vec4 Color;
    void main()
    {
        FragColor = Color;
    }
)";

GL_ID Main;

Mesh Floor = {};
float floor_vertices[] = {
    2,-2,2,
    -2,-2,2,
    -2,-2,10,

    2,-2,10,
    2,-2,2,
    -2,-2,10
};

InitMesh Floor_init = {
    .vertex = vertexShaderSource,
    .fragment = fragmentShaderSource,
    
    .vertices = floor_vertices,
    .size     = sizeof(floor_vertices),
    .type     = GL_STATIC_DRAW
};

unsigned int mvpLocation;
unsigned int colorLocation;

void Rend(HWND hwnd) {
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(Main);

    Mat4 model = Mat4Translate(0,0,0);

    float radYaw = yaw * 3.14159265f / 180.0f;
    float radPitch = pitch * 3.14159265f / 180.0f;

    frontX = cos(radYaw) * cos(radPitch);
    frontY = sin(radPitch);
    frontZ = sin(radYaw) * cos(radPitch);

    UpdateView();

    if (GetAsyncKeyState('W') & 0x8000) {
        camX += cos(radYaw) * speed;
        camZ += sin(radYaw) * speed;
    }

    Mat4 mvp = projection * view * model;

    // Отправляем итоговую матрицу в шейдер (обратите внимание на .m вместо glm::value_ptr)
    glUniformMatrix4fv(mvpLocation, 1, GL_FALSE, &mvp.m[0][0]);
    glUniform4f(colorLocation,0.1,0.2,0.5,0.4);

    glBindVertexArray(Floor.VAO);
    glDrawArrays(GL_TRIANGLES, 0, Floor.vertexcount);
    glBindVertexArray(0);
}

void UserInit() {
    mvpLocation = glGetUniformLocation(Main, "uMVP");
    colorLocation = glGetUniformLocation(Main, "Color");
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WindowContext window = {};

    if (!InitWindow(hInstance, 800, 600, "My 3D OpenGL Application", window)) {
        return -1;
    }

    Init(&Main,&Floor,&Floor_init);

    RenderInit(window.hwnd);

    UserInit();

    MSG msg = {};
    bool running = true;

    while (running) {
        while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                running = false;
            }
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }

        Rend(window.hwnd);

        SwapBuffers(window.hdc);
    }

    CleanupWindow(window);

    CleanGL(&Floor);
    return 0;
}