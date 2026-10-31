#include "render.h"
#include "math.h"
#include "window.h"
#include "engine.h"

#include "images.h"
#include <stdio.h>
#include "math3d.h"

// GLuint fontListBase = 0;

// Point floor_points[4] = {
//     {.x = -5.0f,.y = -1.0f,.z = -5.0f},
//     {.x = 5.0f,.y = -1.0f,.z = -5.0f},
//     {.x = 5.0f,.y = -1.0f,.z = 5.0f},
//     {.x = -5.0f,.y = -1.0f,.z = 5.0f},
// };

// UV floor_uv[4] = {
//     {.x = 0,.y = 0},
//     {.x = 1,.y = 0},
//     {.x = 1,.y = 1},
//     {.x = 0,.y = 1}
// };

// RGB floor_rgb = {
//     .r = 1.0f,
//     .g = 1.0f,
//     .b = 1.0f
// };

// Union Floor {
//     .type = GL_QUADS,
//     .texture = 0,
//     .uv = floor_uv,
//     .points = floor_points,
//     .rgb = &floor_rgb,
//     .size = 4
// };

// Point wall_points[4] {
//     {.x = -5.0f,.y = -1.0f,.z = -4.0f},
//     {.x = -5.0f,.y = 4.0f,.z = -4.0f},
//     {.x = 5.0f,.y = 4.0f,.z = -4.0f},
//     {.x = 5.0f,.y = -1.0f,.z = -4.0f}
// };

// Union Wall {
//     .type = GL_QUADS,
//     .texture = 0,
//     .uv = 0,
//     .points = wall_points,
//     .rgb = 0,
//     .size = 4
// };

// Point cube_points[16] {
//     {.x = 1.0,.y = 1.0,.z = 1.0},
//     {.x = -1.0,.y = 1.0,.z = 1.0},
//     {.x = -1.0,.y = 1.0,.z = -1.0},
//     {.x = 1.0,.y = 1.0,.z = -1.0},

//     {.x = 1.0,.y = 3.0,.z = 1.0},
//     {.x = -1.0,.y = 3.0,.z = 1.0},
//     {.x = -1.0,.y = 3.0,.z = -1.0},
//     {.x = 1.0,.y = 3.0,.z = -1.0},

//     {.x = 1.0,.y = 1.0,.z = 1.0},
//     {.x = 1.0,.y = 3.0,.z = 1.0},
//     {.x = -1.0,.y = 3.0,.z = 1.0},
//     {.x = -1.0,.y = 1.0,.z = 1.0},

//     {.x = 1.0,.y = 1.0,.z = -1.0},
//     {.x = 1.0,.y = 3.0,.z = -1.0},
//     {.x = -1.0,.y = 3.0,.z = -1.0},
//     {.x = -1.0,.y = 1.0,.z = -1.0},
// };

// Union Cube {
//     .type = GL_QUADS,
//     .texture = 0,
//     .uv = 0,
//     .points = cube_points,
//     .rgb = 0,
//     .size = 16
// };

// void Union_draw(Union* uni) {
//     bool have_uv  = uni->uv != nullptr;
//     bool have_rgb = uni->rgb != nullptr;

//     if (have_uv) glBindTexture(GL_TEXTURE_2D, uni->texture);

//     if (have_rgb) glColor3f(uni->rgb->r,uni->rgb->g,uni->rgb->b);
//         else glColor3f(0.5,0.5,0.5);

//     glBegin(uni->type); // GL_QUADS
//         for (uint8_t i = 0;i < uni->size; i++) {
//             if (have_uv) glTexCoord2f(uni->uv[i].x, uni->uv[i].y);
//             glVertex3f(uni->points[i].x, uni->points[i].y, uni->points[i].z);
//         }
//     glEnd();

//     glBindTexture(GL_TEXTURE_2D, 0);
// }

// void InitFont(HWND hwnd, float fontsize,float scale, const char* fontname,GLuint *fontlist) {
//     HDC hdc = GetDC(hwnd);

//     int fontSize = fontsize*scale;

//     HFONT hFont = CreateFontA(
//         fontSize,                   // Высота шрифта в пикселях (отрицательная = в точках)
//         0, 0, 0,
//         FW_BOLD,               // Жирный начертание
//         FALSE, FALSE, FALSE,
//         ANSI_CHARSET,
//         OUT_TT_PRECIS,
//         CLIP_DEFAULT_PRECIS,
//         ANTIALIASED_QUALITY,
//         FF_DONTCARE | DEFAULT_PITCH,
//         fontname          // Название шрифта
//     );

//     HFONT hOldFont = (HFONT)SelectObject(hdc, hFont);

//     if (*fontlist != 0) {
//         glDeleteLists(*fontlist, 96);
//     }
//     *fontlist = glGenLists(96);

//     // «Магия» Windows: конвертирует системный шрифт в растровые списки OpenGL
//     wglUseFontBitmaps(hdc, 32, 96, *fontlist);

//     // Очищаем за собой ресурсы GDI
//     SelectObject(hdc, hOldFont);
//     DeleteObject(hFont);
//     ReleaseDC(hwnd, hdc);
// }

// void RenderText(float x, float y, const char* text, HWND hwnd) {
//     // Сохраняем текущие флаги и настройки OpenGL
//     glPushAttrib(GL_LIST_BIT | GL_CURRENT_BIT);
    
//     // Текст должен рисоваться поверх всего, поэтому отключаем тест глубины и текстуры
//     glDisable(GL_DEPTH_TEST);
//     glDisable(GL_TEXTURE_2D);

//     // Переходим в 2D ортографическую проекцию
//     glMatrixMode(GL_PROJECTION);
//     glPushMatrix();
//     glLoadIdentity();

//     glOrtho(0.0, 1.0, 1.0, 0.0, -1.0, 1.0);

//     glMatrixMode(GL_MODELVIEW);
//     glPushMatrix();
//     glLoadIdentity();

//     glColor3f(0.0f, 1.0f, 0.0f);

//     glRasterPos2f(x, y);

//     // Рендерим строку через списки OpenGL
//     glListBase(fontListBase - 32);
//     glCallLists((GLsizei)strlen(text), GL_UNSIGNED_BYTE, text);

//     // Восстанавливаем матрицы
//     glPopMatrix();
//     glMatrixMode(GL_PROJECTION);
//     glPopMatrix();
//     glMatrixMode(GL_MODELVIEW);

//     // Возвращаем стандартные настройки OpenGL для 3D мира
//     glEnable(GL_DEPTH_TEST);
//     glEnable(GL_TEXTURE_2D);
//     glPopAttrib();
// }

// void Test() {
//     // Сохраняем текущие флаги и настройки OpenGL
//     glPushAttrib(GL_LIST_BIT | GL_CURRENT_BIT);
    
//     // Текст/UI должен рисоваться поверх всего, поэтому отключаем тест глубины и текстуры
//     glDisable(GL_DEPTH_TEST);
//     glDisable(GL_TEXTURE_2D);

//     // Переходим в 2D ортографическую проекцию
//     glMatrixMode(GL_PROJECTION);
//     glPushMatrix();
//     glLoadIdentity();

//     // Задаем область экрана: от 0 до 1 по X и Y. 
//     // Обратите внимание на порядок Y (1.0, 0.0), чтобы Y=0 был сверху, а Y=1 снизу (удобно для UI).
//     glOrtho(0.0, 1.0, 1.0, 0.0, -1.0, 1.0);

//     glMatrixMode(GL_MODELVIEW);
//     glPushMatrix();
//     glLoadIdentity();

//     // Устанавливаем серый цвет
//     glColor3f(0.5f, 0.5f, 0.5f);

//     // РИСУЕМ КВАДРАТ (ПРАВИЛЬНЫЕ КООРДИНАТЫ)
//     glBegin(GL_QUADS);
//         glVertex2d(0.2f, 0.4f); // Левый верхний угол
//         glVertex2d(0.4f, 0.4f); // Правый верхний угол
//         glVertex2d(0.4f, 0.6f); // Правый нижний угол
//         glVertex2d(0.2f, -1.0f); // Левый нижний угол
//     glEnd();

//     // Восстанавливаем матрицы ModelView
//     glPopMatrix();
    
//     // Восстанавливаем матрицы Projection
//     glMatrixMode(GL_PROJECTION);
//     glPopMatrix();
    
//     // Возвращаем режим обратно на ModelView (хорошая практика)
//     glMatrixMode(GL_MODELVIEW);

//     // Возвращаем стандартные настройки OpenGL для 3D мира
//     glEnable(GL_DEPTH_TEST);
//     glEnable(GL_TEXTURE_2D);
//     glPopAttrib();
// }

void wm_size(HWND hwnd, LPARAM lParam) {
    if (!glad_glViewport) return;

    glViewport(0, 0, LOWORD(lParam), HIWORD(lParam));
    
    projection = Mat4Perspective(fov, (float)LOWORD(lParam) / (float)HIWORD(lParam), 0.1f, 100.0f);
}

inline void _initrender(HWND hwnd) {
    window_sizes size = rect_ww(hwnd);

    projection = Mat4Perspective(fov, (float)size.width / (float)size.height, 0.1f, 100.0f);; // NOTE FOV
}

void RenderInit(HWND hwnd) {
    // Floor.texture = Load_BMP("images/floor.bmp",0,0);

    // window_sizes size = rect_ww(hwnd);

    // InitFont(hwnd,18,size.height / 600,"Monospace Neon",&fontListBase); // NOTE

    // Objects[0] = &Floor;
    // Objects[1] = &Wall;
    // Objects[2] = &Cube;
    // fov = 120;

    _initrender(hwnd);
}

// float superRaycastToWall(float origX, float origY, float origZ, 
//                          float dirX,  float dirY,  float dirZ,
//                          float wallMinX, float wallMaxX, 
//                          float wallMinY, float wallMaxY, 
//                          float wallZ) 
// {
//     // Нормаль
//     float length = std::sqrt(dirX * dirX + dirY * dirY + dirZ * dirZ);
//     if (length < 0.00001f) {
//         return -1.0f;
//     }

//     float nDirX = dirX / length;
//     float nDirY = dirY / length;
//     float nDirZ = dirZ / length;
//     if (nDirZ > -0.0001f && nDirZ < 0.0001f) {
//         return -1.0f; 
//     }

//     // t — это расстояние (в метрах/единицах) до бесконечной плоскости стены
//     float t = (wallZ - origZ) / nDirZ;

//     // Если стена осталась позади спины игрока, то лететь некуда
//     if (t < 0.0f) {
//         return -1.0f;
//     }

//     // Находим точные 3D координаты, где луч пробил плоскость
//     float hitX = origX + nDirX * t;
//     float hitY = origY + nDirY * t;

//     if (hitX >= wallMinX && hitX <= wallMaxX &&
//         hitY >= wallMinY && hitY <= wallMaxY) 
//     {
//         return t; // ЕСТЬ ПРОБИТИЕ! Возвращаем точную дистанцию
//     }

//     return -1.0f; // Пролетели мимо краев прямоугольника
// }

// void RenderFrame(HWND hwnd) {
//     glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

//     // --- 2. ВЫЧИСЛЕНИЕ НАПРАВЛЕНИЯ ВЗГЛЯДА (Вектор Front) ---
//     // Переводим углы в радианы и считаем, куда направлен нос камеры
//     float radYaw = yaw * 3.14159265f / 180.0f;
//     float radPitch = pitch * 3.14159265f / 180.0f;

//     float frontX = cos(radYaw) * cos(radPitch);
//     float frontY = sin(radPitch);
//     float frontZ = sin(radYaw) * cos(radPitch);

//     float speed = 0.05f;

//     float moveX = cos(radYaw);
//     float moveZ = sin(radYaw);

//     bool canX = true;
//     bool canZ = true;
//     bool standing = false;
//     float playerradius = 0.2f;
//     float playerHeight = 1.6f;

//     float nextMoveX = 0;
//     float nextMoveZ = 0;
//     if (GetAsyncKeyState('W') & 0x8000) {
//         nextMoveX += moveX;
//         nextMoveZ += moveZ;
//     }
//     if (GetAsyncKeyState('S') & 0x8000) {
//         nextMoveX += -moveX;
//         nextMoveZ += -moveZ;
//     }
//     if (GetAsyncKeyState('D') & 0x8000) {
//         nextMoveX += -moveZ;
//         nextMoveZ += moveX;
//     }
//     if (GetAsyncKeyState('A') & 0x8000) {
//         nextMoveX += moveZ;
//         nextMoveZ += -moveX;
//     }

//     for (uint8_t i = 0; Objects[i]; i++) {
//         Union* uni = Objects[i];
        
//         float minX = fminf(uni->points[0].x, uni->points[2].x);
//         float maxX = fmaxf(uni->points[0].x, uni->points[2].x);
//         float minZ = fminf(uni->points[0].z, uni->points[2].z);
//         float maxZ = fmaxf(uni->points[0].z, uni->points[2].z);
//         float minY = fminf(uni->points[0].y, uni->points[1].y);
//         float maxY = fmaxf(uni->points[0].y, uni->points[1].y);

//         if (camX >= minX - playerradius && camX <= maxX + playerradius &&
//             camZ >= minZ - playerradius && camZ <= maxZ + playerradius) {
            
//             float playerFeetY = camY - playerHeight;

//             if (playerFeetY >= maxY - 0.3f && playerFeetY <= maxY + 0.3f && camY >= maxY) {
//                 standing = true;
//                 camY = maxY + playerHeight;
//             }
//             else if (camY >= minY && playerFeetY <= maxY) {
//                 if (fabs(uni->points[0].z - uni->points[2].z) < 0.01f) {
//                     float wallZ = uni->points[0].z;
                    
//                     if (camZ > wallZ && nextMoveZ < 0) {
//                         canZ = false; // Йдемо в стіну з одного боку
//                     } else if (camZ < wallZ && nextMoveZ > 0) {
//                         canZ = false; // Йдемо в стіну з іншого боку
//                     }
//                 } 
//                 else if (fabs(uni->points[0].x - uni->points[2].x) < 0.01f) {
//                     float wallX = uni->points[0].x;
                    
//                     if (camX > wallX && nextMoveX < 0) {
//                         canX = false;
//                     } else if (camX < wallX && nextMoveX > 0) {
//                         canX = false;
//                     }
//                 }
//             }
//         }
//     }
//     if (!standing) camY -= 0.1;
//     camX += canX ? nextMoveX * speed : 0;
//     camZ += canZ ? nextMoveZ * speed : 0;

//     // --- 3. НАСТРОЙКА GLULOOKAT ---
//     glMatrixMode(GL_MODELVIEW);
//     glLoadIdentity();

//     // Самый главный секрет игр: 
//     // Мы стоим в точке (camX, camY, camZ) и смотрим в точку ТОЧНО ПЕРЕД СОБОЙ (позиция + вектор направления)
//     gluLookAt(
//         camX, camY, camZ,                        // Где стоит камера
//         camX + frontX, camY + frontY, camZ + frontZ, // Куда она смотрит
//         0.0f, 1.0f, 0.0f                         // Верх
//     );

//     for (Union* obj : Objects) {
//         if (obj == nullptr) continue;
//         Union_draw(obj);
//     }
    
//     if (superRaycastToWall(camX,camY,camZ,frontX,frontY,frontZ,-5.0,5.0,-1.0,4.0,-4.0) > 0.0f) RenderText(0.05f, 0.05f, "ENGINE v1.0 - OPENGL", hwnd);
//     char textBuffer[64];
//     // Форматуємо рядок, залишаючи 2 знаки після коми (%.2f)
//     snprintf(textBuffer, sizeof(textBuffer), "POS: X=%.2f Z=%.2f Y=%.2f", camX, camZ, camY);

//     // Виводимо оновлений текст на екран
//     RenderText(0.05f, 0.15f, textBuffer, hwnd);

//     Test();
// }