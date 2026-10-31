#pragma once

#include <cstdint>
#include <cmath>

struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;
};

struct Mat4 {
    // Двумерный массив: m[столбец][строка]
    float m[4][4];

    // Перегрузка умножения двух матриц (Mat4 * Mat4)
    Mat4 operator*(const Mat4& B) const {
        Mat4 result = {};

        for (int col = 0; col < 4; ++col) {      // По столбцам матрицы B
            for (int row = 0; row < 4; ++row) {   // По строкам матрицы A (*this)
                result.m[col][row] = 
                    m[0][row] * B.m[col][0] +
                    m[1][row] * B.m[col][1] +
                    m[2][row] * B.m[col][2] +
                    m[3][row] * B.m[col][3];
            }
        }

        return result;
    }

    // Перегрузка умножения матрицы на 3D вектор (Mat4 * Vec3)
    Vec4 operator*(const Vec3& v) const {
        return Vec4{
            m[0][0]*v.x + m[1][0]*v.y + m[2][0]*v.z + m[3][0]*1.0f,
            m[0][1]*v.x + m[1][1]*v.y + m[2][1]*v.z + m[3][1]*1.0f,
            m[0][2]*v.x + m[1][2]*v.y + m[2][2]*v.z + m[3][2]*1.0f,
            m[0][3]*v.x + m[1][3]*v.y + m[2][3]*v.z + m[3][3]*1.0f
        };
    }
};

// 1. Единичная матрица (Identity)
inline Mat4 Mat4Identity() {
    Mat4 res = {};
    res.m[0][0] = 1.0f;
    res.m[1][1] = 1.0f;
    res.m[2][2] = 1.0f;
    res.m[3][3] = 1.0f;
    return res;
}

// 2. Смещение / Параллельный перенос (Translation)
inline Mat4 Mat4Translate(float x, float y, float z) {
    Mat4 res = Mat4Identity();
    res.m[3][0] = x;
    res.m[3][1] = y;
    res.m[3][2] = z;
    return res;
}

inline Mat4 Mat4Translate(Vec3 v) {
    return Mat4Translate(v.x, v.y, v.z);
}

// 3. Масштабирование (Scale)
inline Mat4 Mat4Scale(float x, float y, float z) {
    Mat4 res = Mat4Identity();
    res.m[0][0] = x;
    res.m[1][1] = y;
    res.m[2][2] = z;
    return res;
}

inline Mat4 Mat4Scale(Vec3 v) {
    return Mat4Scale(v.x, v.y, v.z);
}

// 4. Поворот вокруг оси X (Pitch)
inline Mat4 Mat4RotateX(float angleRad) {
    Mat4 res = Mat4Identity();
    float c = cosf(angleRad);
    float s = sinf(angleRad);

    res.m[1][1] =  c;  res.m[2][1] = -s;
    res.m[1][2] =  s;  res.m[2][2] =  c;
    return res;
}

// 5. Поворот вокруг оси Y (Yaw)
inline Mat4 Mat4RotateY(float angleRad) {
    Mat4 res = Mat4Identity();
    float c = cosf(angleRad);
    float s = sinf(angleRad);

    res.m[0][0] =  c;  res.m[2][0] =  s;
    res.m[0][2] = -s;  res.m[2][2] =  c;
    return res;
}

// 6. Поворот вокруг оси Z (Roll)
inline Mat4 Mat4RotateZ(float angleRad) {
    Mat4 res = Mat4Identity();
    float c = cosf(angleRad);
    float s = sinf(angleRad);

    res.m[0][0] =  c;  res.m[1][0] = -s;
    res.m[0][1] =  s;  res.m[1][1] =  c;
    return res;
}

// 7. Матрица перспективной проекции (Perspective Projection)
inline Mat4 Mat4Perspective(float fovRad, float aspect, float nearZ, float farZ) {
    Mat4 res = {};
    float tanHalfFov = tanf(fovRad / 2.0f);

    res.m[0][0] = 1.0f / (aspect * tanHalfFov);
    res.m[1][1] = 1.0f / tanHalfFov;
    res.m[2][2] = -(farZ + nearZ) / (farZ - nearZ);
    res.m[2][3] = -1.0f; // Флаг для W (перспектива)
    res.m[3][2] = -(2.0f * farZ * nearZ) / (farZ - nearZ);
    
    return res;
}

// 8. Матрица вида (LookAt)
inline Mat4 Mat4Lookat(Vec3 eye, Vec3 target, Vec3 up) {
    Vec3 f = { eye.x - target.x, eye.y - target.y, eye.z - target.z };
    float fLen = sqrt(f.x * f.x + f.y * f.y + f.z * f.z);
    f.x /= fLen; f.y /= fLen; f.z /= fLen;

    // Вычисляем Right (r) = up x f
    Vec3 r = {
        up.y * f.z - up.z * f.y,
        up.z * f.x - up.x * f.z,
        up.x * f.y - up.y * f.x
    };
    float rLen = sqrt(r.x * r.x + r.y * r.y + r.z * r.z);
    r.x /= rLen; r.y /= rLen; r.z /= rLen;

    // Вычисляем Up (u) = f x r
    Vec3 u = {
        f.y * r.z - f.z * r.y,
        f.z * r.x - f.x * r.z,
        f.x * r.y - f.y * r.x
    };

    Mat4 matrix = {};
    
    // Столбец 0 (Right)
    matrix.m[0][0] = r.x;  matrix.m[0][1] = u.x;  matrix.m[0][2] = f.x;  matrix.m[0][3] = 0.0f;
    // Столбец 1 (Up)
    matrix.m[1][0] = r.y;  matrix.m[1][1] = u.y;  matrix.m[1][2] = f.y;  matrix.m[1][3] = 0.0f;
    // Столбец 2 (Forward)
    matrix.m[2][0] = r.z;  matrix.m[2][1] = u.z;  matrix.m[2][2] = f.z;  matrix.m[2][3] = 0.0f;
    
    // Столбец 3 (Перенос / Трансляция)
    matrix.m[3][0] = -(r.x * eye.x + r.y * eye.y + r.z * eye.z);
    matrix.m[3][1] = -(u.x * eye.x + u.y * eye.y + u.z * eye.z);
    matrix.m[3][2] = -(f.x * eye.x + f.y * eye.y + f.z * eye.z);
    matrix.m[3][3] = 1.0f;

    return matrix;
}