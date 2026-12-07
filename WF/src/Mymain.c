#include "window.h"
#include "OpenGL.h"
#include "Fonts.h"

GLuint shadertest;

float vertices[] = {
     0.0f,  0.5f, // Верх
     0.5f, -0.5f, // Право
    -0.5f, -0.5f  // Лево
};

const char* vsSrc = 
    "#version 460 core\n"
    "layout (location = 0) in vec2 aPos;\n"
    "uniform vec2 uOffset;\n" // Позиция от -1.0 до 1.0
    "uniform vec2 uScale;\n"  // Размер объекта
    "void main() {\n"
    "    vec2 pos = aPos * uScale + uOffset;\n"
    "    gl_Position = vec4(pos, 0.0, 1.0);\n"
    "}\0";

const char* fsSrc = 
    "#version 460 core\n"
    "out vec4 FragColor;\n"
    "uniform vec4 uColor;\n" // Цвет RGBA
    "void main() {\n"
    "    FragColor = uColor;\n"
    "}\0";


HANDLE handle;

PointsLetter p = {};

GLuint glyphVAO, glyphVBO;

WindowHandle userinit() {
    WindowHandle h = CreateWindowC((WindowConfig){
        .className = "TestingClass",
        .title = "Test",
        .width = 800,.height = 600,
        .style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX
    });

    HANDLE handle = CreateFileA(
        "C:\\Windows\\Fonts\\arial.ttf",
        GENERIC_READ,
        FILE_SHARE_READ,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (handle == INVALID_HANDLE_VALUE) {
        printf("Ошибка открытия файла. Код: %lu\n", GetLastError());
    }

    // printf("0x%08X\n",FindTableOffset(handle,"cmap"));
    p = ttf_GetPoints(
        handle,
        ttf_GetGlyphID(handle,L'И',3,1)
    );

    printf("%d\n",p.pts[0].x);

    return h;
}

Mesh tri = {};
Object triangle = {
    .coordinates = {
        .x = 0,.y = 0
    },
    .scale = {
        .scaleX = 1, .scaleY = 1
    },
    .color = {
        .r = 0.9f, .g = 0.2f, .b = 0.2f, .a = 1.0f
    },
    .mesh = &tri
};

void userinit_opengl() {
    shadertest = CompileShader(vsSrc,fsSrc);

    tri = CreateMesh(vertices,sizeof(vertices),3);

    float* verts = (float*)malloc(p.ptsCount * 2 * sizeof(float));
    for (uint16_t i = 0; i < p.ptsCount; i++) { // Строго < p.ptsCount!
        verts[i * 2 + 0] = (p.pts[i].x / 1500.0f) - 0.5f;
        verts[i * 2 + 1] = (p.pts[i].y / 1500.0f) - 0.5f;
    }
    printf("Vert: %.2f, %.2f\n", verts[0], verts[1]);

    glGenVertexArrays(1, &glyphVAO);
    glGenBuffers(1, &glyphVBO);

    glBindVertexArray(glyphVAO);
    glBindBuffer(GL_ARRAY_BUFFER, glyphVBO);
    glBufferData(GL_ARRAY_BUFFER, p.ptsCount * 2 * sizeof(float), verts, GL_STATIC_DRAW);

    // Предполагаем, что в твоем вершинном шейдере layout(location = 0) in vec2 aPos;
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    free(verts);
}

void userrun(HDC hdc) {
    glClearColor(0.12f, 0.12f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // // 2. Включаем нашу шейдерную программу
    glUseProgram(shadertest);

    // DrawObject(shadertest,&triangle);

    // Передаем нормальный масштаб, нулевой сдвиг и яркий зеленый цвет
    glUniform2f(glGetUniformLocation(shadertest, "uScale"), 1.0f, 1.0f);
    glUniform2f(glGetUniformLocation(shadertest, "uOffset"), 0.0f, 0.0f);
    glUniform4f(glGetUniformLocation(shadertest, "uColor"), 0.2f, 0.9f, 0.4f, 1.0f);

    glBindVertexArray(glyphVAO);
    glDrawArrays(GL_LINE_LOOP, 0, p.ptsCount);

    // 4. Меняем буферы местами (выводим нарисованный кадр в окно)
    SwapBuffers(hdc);
}

void useronclick(ClickInfo info) {
    printf("%d\n",CheckForClick(tri,info.NDC));
}

void userend() {
    free(p.pts);

    CloseHandle(handle);
}