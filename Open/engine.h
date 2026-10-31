#pragma once

#include "stdint.h"
#include "math3d.h"

// #include <GL/gl.h>
// #include <GL/glu.h>

void SetPerspective(float fovgrad,float aspect,float nearz,float farz);

void UpdateView();

extern float fov;
extern float sensitivity;

extern float speed;

extern float camX;
extern float camY;
extern float camZ;
extern float frontX;
extern float frontY;
extern float frontZ;

extern Mat4 projection;
extern Mat4 view;

// #define MAX_OBJ 10

// typedef Vec3 Point;

// void Move_Vec3(Point* points,uint8_t size,Vec3* offset);

// struct RGB {
//     float r,g,b;
// };

// struct UV {
//     float x,y;
// };

// struct Union {
//     uint8_t type;
//     GLuint texture;
//     UV* uv;
//     Point* points;
//     RGB* rgb;
//     uint16_t size;
// };

// extern Union* Objects[MAX_OBJ];