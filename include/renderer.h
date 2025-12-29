#ifndef RENDERER_H
#define RENDERER_H

#include "math3d.h"
#include "header.h"

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 360
#define DEPTH_BUFFER_SIZE (SCREEN_WIDTH * SCREEN_HEIGHT)


// Depth buffer for 3D features
extern float depth_buffer[DEPTH_BUFFER_SIZE];

// Clears the depth buffer to erase far distances
void clear_depth_buffer(void);

// Convert 3D world coordinate to 2D screen coordinate
Vec3d project_3d_to_2d(Vec3d point, Mat4x4 view_proj_matrix);

// Draw a 3D triangle (wireframe)
void draw_triangle_3d_wireframe(Triangle3D triangle, Mat4x4 transform);

// Draw a 3D triangle (filled with depth buffer)
void draw_triangle_3d_filled(Triangle3D triangle, Mat4x4 transform);

void draw_line_bresenham(int x0, int y0, int x1, int y1, Color color);

extern Color framebuffer[SCREEN_HEIGHT][SCREEN_WIDTH];

#endif