#include "OpenGL.h"

// Returns program
GLuint CompileShader(const char* vsSrc,const char* fsSrc) {
    GLuint vs = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs, 1, &vsSrc, 0);
    glCompileShader(vs);

    GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs, 1, &fsSrc, 0);
    glCompileShader(fs);

    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vs);
    glAttachShader(shaderProgram, fs);
    glLinkProgram(shaderProgram);
    glDeleteShader(vs);
    glDeleteShader(fs);

    return shaderProgram;
}

void InitOpenGL(WindowHandle hwnd) {
    PIXELFORMATDESCRIPTOR pfd = { 
        sizeof(pfd), 1, 
        PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER, 
        PFD_TYPE_RGBA, 
        32 
    };
    
    // Временный контекст (нужен Windows, чтобы получить доступ к современному OpenGL)
    HWND dummy = CreateWindowA("STATIC", "", 0, 0, 0, 0, 0, 0, 0, 0, 0);
    HDC dDC = GetDC(dummy);
    SetPixelFormat(dDC, ChoosePixelFormat(dDC, &pfd), &pfd);
    HGLRC dRC = wglCreateContext(dDC);
    wglMakeCurrent(dDC, dRC);

    // Получаем функцию создания OpenGL 4.6
    HGLRC (WINAPI *wglCreateContextAttribsARB)(HDC, HGLRC, const int*) = (void*)wglGetProcAddress("wglCreateContextAttribsARB");

    wglMakeCurrent(0, 0);
    wglDeleteContext(dRC);
    DestroyWindow(dummy);

    // Включаем OpenGL 4.6 на вашем настоящем окне
    HDC dc = GetDC(hwnd);
    SetPixelFormat(dc, ChoosePixelFormat(dc, &pfd), &pfd);
    int attribs[] = { 
        0x2091, 4, 
        0x2092, 6, 
        0x9126, 1, 
        0 
    }; // Версия 4.6 Core
    wglMakeCurrent(dc, wglCreateContextAttribsARB(dc, 0, attribs));

    gladLoadGL();
}

///////////////////

Mesh CreateMesh(const float* vertices, size_t sizeofvertices, GLsizei vertexcount) {
    Mesh m = {.vertexcount = vertexcount};
    
    glCreateVertexArrays(1, &m.vao);
    glCreateBuffers(1, &m.vbo);

    glNamedBufferStorage(m.vbo, sizeofvertices, vertices, 0);
    glVertexArrayVertexBuffer(m.vao, 0, m.vbo, 0, 2 * sizeof(float));

    glEnableVertexArrayAttrib(m.vao, 0);
    glVertexArrayAttribFormat(m.vao, 0, 2, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(m.vao, 0, 0);

    return m;
}

void DrawObject(GLuint shader, const Object* obj) {
    GLint locOffset = glGetUniformLocation(shader, "uOffset");
    GLint locScale  = glGetUniformLocation(shader, "uScale");
    GLint locColor  = glGetUniformLocation(shader, "uColor"); // Cache TODO

    // Передаем данные объекта в видеокарту
    glUniform2f(locOffset, obj->coordinates.x, obj->coordinates.y);
    glUniform2f(locScale, obj->scale.scaleX, obj->scale.scaleY);
    glUniform4f(locColor, obj->color.r, obj->color.g, obj->color.b, obj->color.a);

    // Рисуем его форму
    glBindVertexArray(obj->mesh->vao);
    glDrawArrays(GL_TRIANGLES, 0, obj->mesh->vertexcount);
}

bool CheckForClick(Mesh mesh,Vec2 NDC) {
    GLsizei countvertex = mesh.vertexcount;
    Vec2 vertices[countvertex] = {};
    glGetNamedBufferSubData(mesh.vbo, 0, sizeof(vertices), vertices);
    for (int i = 0;i<countvertex;i++) {
        if (countvertex - 1 == i) {
            if (!(EdgeSign(NDC,vertices[i],vertices[0]) < 0)) {
                return false;
            }
        } else {
            if (!(EdgeSign(NDC,vertices[i],vertices[i+1]) < 0)) {
                return false;
            }
        }
        // printf("%2.2f\n",vertices[i]);
    }
    return true;
}

// Src needs to be CCW-rotated
void EarClipping(const Vec2* src,uint16_t size,Vec2* out) {

}

void ReverseArray(float array[],uint16_t size) {
    float reversed[size] = {};
    for (uint16_t i = 0, n = size-1;i < size;i++,n--) {
        reversed[i] = array[n];
    }

    for (uint16_t i = 0;i<size;i++) {
        array[i] = reversed[i];
    }
}

float EdgeSign(Vec2 p,Vec2 a,Vec2 b) {
    return (p.x - a.x)*(a.y - b.y) - (p.y - a.y)*(a.x - b.x);
}

float Cross(Vec2 a,Vec2 b,Vec2 c) {
    return (b.x - a.x)*(c.y - b.y) - (b.y - a.y)*(c.x - b.x);
}