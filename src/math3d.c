#include "math3d.h"
#include <math.h>

// Vector operations

Vec3d vec3d_add(Vec3d a, Vec3d b) {
    return (Vec3d){a.x + b.x, a.y + b.y, a.z + b.z};
}

Vec3d vec3d_sub(Vec3d a, Vec3d b) {
    return (Vec3d){a.x - b.x, a.y - b.y, a.z - b.z};
}

Vec3d vec3d_mul(Vec3d v, float scalar) {
    return (Vec3d){v.x * scalar, v.y * scalar, v.z * scalar};
}

Vec3d vec3d_div(Vec3d v, float scalar) {
    return (Vec3d){v.x / scalar, v.y / scalar, v.z / scalar};
}

float vec3d_dot(Vec3d a, Vec3d b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3d vec3d_cross(Vec3d a, Vec3d b) {
    return (Vec3d){
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

float vec3d_len(Vec3d v) {
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

Vec3d vec3d_normalize(Vec3d v) {
    float len = vec3d_len(v);
    if (len > 0) {
        return vec3d_div(v, len);
    }
    return v;
}

// Matrix operations

Mat4x4 mat4x4_identity(void) {
    Mat4x4 m = {0};
    m.m[0][0] = 1.0f;
    m.m[1][1] = 1.0f;
    m.m[2][2] = 1.0f;
    m.m[3][3] = 1.0f;
    return m;
}

Mat4x4 mat4x4_mul(Mat4x4 a, Mat4x4 b) {
    Mat4x4 result = {0};
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            result.m[i][j] =
                a.m[i][0] * b.m[0][j] +
                a.m[i][1] * b.m[1][j] +
                a.m[i][2] * b.m[2][j] +
                a.m[i][3] * b.m[3][j];
        }
    }
    return result;
}

Vec3d mat4x4_mul_vec3d(Mat4x4 m, Vec3d v) {
    float x = m.m[0][0] * v.x + m.m[0][1] * v.y + m.m[0][2] * v.z + m.m[0][3];
    float y = m.m[1][0] * v.x + m.m[1][1] * v.y + m.m[1][2] * v.z + m.m[1][3];
    float z = m.m[2][0] * v.x + m.m[2][1] * v.y + m.m[2][2] * v.z + m.m[2][3];
    float w = m.m[3][0] * v.x + m.m[3][1] * v.y + m.m[3][2] * v.z + m.m[3][3];
    
    if (w != 0.0f) {
        x /= w;
        y /= w;
        z /= w;
    }
    
    return (Vec3d){x, y, z};
}

Mat4x4 mat4x4_translation(float x, float y, float z) {
    Mat4x4 m = mat4x4_identity();
    m.m[0][3] = x;
    m.m[1][3] = y;
    m.m[2][3] = z;
    return m;
}

Mat4x4 mat4x4_rotation_x(float angle) {
    float c = cosf(angle);
    float s = sinf(angle);
    Mat4x4 m = mat4x4_identity();
    m.m[1][1] = c;
    m.m[1][2] = -s;
    m.m[2][1] = s;
    m.m[2][2] = c;
    return m;
}

Mat4x4 mat4x4_rotation_y(float angle) {
    float c = cosf(angle);
    float s = sinf(angle);
    Mat4x4 m = mat4x4_identity();
    m.m[0][0] = c;
    m.m[0][2] = s;
    m.m[2][0] = -s;
    m.m[2][2] = c;
    return m;
}

Mat4x4 mat4x4_rotation_z(float angle) {
    float c = cosf(angle);
    float s = sinf(angle);
    Mat4x4 m = mat4x4_identity();
    m.m[0][0] = c;
    m.m[0][1] = -s;
    m.m[1][0] = s;
    m.m[1][1] = c;
    return m;
}

Mat4x4 mat4x4_scaling(float x, float y, float z) {
    Mat4x4 m = mat4x4_identity();
    m.m[0][0] = x;
    m.m[1][1] = y;
    m.m[2][2] = z;
    return m;
}

Mat4x4 mat4x4_perspective(float fov, float aspect, float near, float far) {
    Mat4x4 m = {0};
    float f = 1.0f / tanf(fov / 2.0f);
    m.m[0][0] = f / aspect;
    m.m[1][1] = f;
    m.m[2][2] = (far + near) / (near - far);
    m.m[2][3] = (2.0f * far * near) / (near - far);
    m.m[3][2] = -1.0f;
    return m;
}