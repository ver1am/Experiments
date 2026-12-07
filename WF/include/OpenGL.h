#pragma once

typedef struct {
    float x,y;
} Vec2;

#include "external/include/glad/glad.h"
#include "window.h"

typedef struct {
    GLuint vao,vbo; // VBO data VAO how read
    GLsizei vertexcount;
} Mesh;

typedef struct {
    Mesh* mesh;         // Указатель на форму
    struct {
        float x, y;
    } coordinates;
    struct {
        float scaleX, scaleY;
    } scale;
    struct {
        float r, g, b, a;
    } color;
} Object;

GLuint CompileShader(const char* vsSrc,const char* fsSrc);

void InitOpenGL(WindowHandle hwnd);

Mesh CreateMesh(const float *vertices, size_t sizeofvertices, GLsizei vertexcount);

void DrawObject(GLuint shader, const Object *obj);

bool CheckForClick(Mesh mesh, Vec2 NDC);

void ReverseArray(float array[], uint16_t size);

float EdgeSign(Vec2 p, Vec2 a, Vec2 b);

float Cross(Vec2 a, Vec2 b, Vec2 c);
