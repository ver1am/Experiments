#include "include/glad/glad.h"

typedef unsigned int GL_ID;

struct Mesh {
    GL_ID VAO,VBO;
    int vertexcount;
};

struct InitMesh {
    const char* vertex;
    const char* fragment;

    float* vertices;
    int size;
    uint16_t type; // GL_STATIC_DRAW GL_DYNAMIC_DRAW
};

unsigned int compile(const char* vertex,const char* fragment) {
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertex, 0);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragment, 0);
    glCompileShader(fragmentShader);

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return shaderProgram;
}

void Init(GL_ID* programid,Mesh* m,InitMesh* init) {
    *programid = compile(init->vertex,init->fragment);

    glGenVertexArrays(1, &m->VAO);
    glGenBuffers(1, &m->VBO);

    glBindVertexArray(m->VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m->VBO);
    glBufferData(GL_ARRAY_BUFFER, init->size, init->vertices, init->type);
    m->vertexcount = init->size;

    // ВНИМАНИЕ: теперь шаг 3 флоата (X, Y, Z) вместо 2!
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // ВАЖНО для 3D: включаем тест глубины (чтобы ближние объекты загораживали дальние)
    glEnable(GL_DEPTH_TEST);
}

void CleanGL(Mesh* mesh) {
    glDeleteVertexArrays(1, &mesh->VAO);
    glDeleteBuffers(1, &mesh->VBO);
}