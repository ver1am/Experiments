#include "engine.h"

float fov = 45;
float sensitivity = 0.15f;

float speed = 0.05;

float camX   = 0.0f;
float camY   = 0.0f;
float camZ   = 2.0f;

float frontX = 0.0f;
float frontY = 0.0f;
float frontZ = 1.0f;

Mat4 projection = {};
Mat4 view       = Mat4Lookat({.x = camX,.y = camY,.z = camZ},{.x = camX+frontX,.y = camY+frontY,.z = camZ+frontZ},{.x = 0,.y = 1,.z = 0});

void SetPerspective(float fovgrad,float aspect,float nearz,float farz) {
    float fovRad = fovgrad * (3.14159265f / 180.0f);
    projection = Mat4Perspective(fovRad, aspect, nearz, farz);
}

void UpdateView() {
    view = Mat4Lookat(
        {.x = camX,.y = camY,.z = camZ},
        {.x = camX+frontX,.y = camY+frontY,.z = camZ+frontZ},
        {.x = 0,.y = 1,.z = 0}
    );
}

// Union* Objects[MAX_OBJ] = {};

// void Move_Vec3(Point* points,uint8_t size,Vec3* offset) {
//     for (uint8_t i = 0;i<size;i++) {
//         points[i].x += offset->x;
//         points[i].y += offset->y;
//         points[i].z += offset->z;
//     }
// }