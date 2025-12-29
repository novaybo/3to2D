#ifndef MATH3D_H
#define MATH3D_H

#include <math.h>


// 3D Vector
typedef struct {
    float x, y, z;
} Vec3d;

// 4x4 Matrix (for transformations*)
typedef struct {
    float m[4][4];
} Mat4x4;

// 3D Vertex with color
typedef struct {
    Vec3d position;
    int color;  // RGB packed as 0xRRGGBB
} Vertex3D;

// Triangle in 3D space
typedef struct {
    Vertex3D v[3];
} Triangle3D;

// Basic vector operations
Vec3d vec3d_add(Vec3d a, Vec3d b);
Vec3d vec3d_sub(Vec3d a, Vec3d b);
Vec3d vec3d_mul(Vec3d v, float scalar);
Vec3d vec3d_div(Vec3d v, float scalar);
float vec3d_dot(Vec3d a, Vec3d b);
Vec3d vec3d_cross(Vec3d a, Vec3d b);
float vec3d_length(Vec3d v);
Vec3d vec3d_normalize(Vec3d v);

// Matrix operations
Mat4x4 mat4x4_identity(void);
Mat4x4 mat4x4_mul(Mat4x4 a, Mat4x4 b);
Vec3d mat4x4_mul_vec3d(Mat4x4 m, Vec3d v);
Mat4x4 mat4x4_translation(float x, float y, float z);
Mat4x4 mat4x4_rotation_x(float angle);
Mat4x4 mat4x4_rotation_y(float angle);
Mat4x4 mat4x4_rotation_z(float angle);
Mat4x4 mat4x4_scaling(float x, float y, float z);
Mat4x4 mat4x4_perspective(float fov, float aspect, float near, float far); //**

#endif


// * Transformations are operations that move, rotate, scale or
//   project 3D points/objects in space using matrix multiplication.

// **
//  fov: Field of View (angle in radians) – wider/more narrow view.
//  aspect: Aspect Ratio (width/height) – corrects for screen shape.
//  near: Near clipping plane – minimum visible distance.
//  far: Far clipping plane – maximum visible distance.