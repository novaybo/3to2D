#include "renderer.h"
#include "header.h"
#include <math.h>
#include <float.h>
#include <stdlib.h>


// This code implements 3D graphics pipeline fundamentals
// Depth buffer stores the z-distance for each pixel
// projected_3d_to_2d function projects 3D points to 2D screen space
// via using homogeneous coordinates and perspective division
// and wireframe rendering (a method of drawing 3D objects using only their edges)


float depth_buffer[DEPTH_BUFFER_SIZE];

// Clears the depth buffer by setting all values to maximum float
void clear_depth_buffer(void) {

    for (int i = 0; i < DEPTH_BUFFER_SIZE; i++) {
        depth_buffer[i] = FLT_MAX;  // Start with far distance
    }
}

// Projects a 3D point to 2D screen space using a view-projection matrix
Vec3d project_3d_to_2d(Vec3d point, Mat4x4 view_proj_matrix) {
    
    Vec3d projected = mat4x4_mul_vec3d(view_proj_matrix, point);

    float screen_x = (projected.x + 1.0f) * 0.5f * SCREEN_WIDTH;
    float screen_y = (1.0f - projected.y) * 0.5f * SCREEN_HEIGHT;

    return (Vec3d){screen_x, screen_y, projected.z};
}

// Draws a line using Bresenham's line algorithm
void draw_line_bresenham(int x0, int y0, int x1, int y1, Color color) {
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;

    while (1) {
        // Set pixel in framebuffer (adjust based on your actual framebuffer)
        if (x0 >= 0 && x0 < SCREEN_WIDTH && y0 >= 0 && y0 < SCREEN_HEIGHT) {
            framebuffer[y0][x0] = color;
        }

        if (x0 == x1 && y0 == y1) break;
        
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y0 += sy;
        }
    }
}

// Draws a 3D triangle in wireframe mode after transforming it
void draw_triangle_3d_wireframe(Triangle3D triangle, Mat4x4 transform) {

    Vec3d screen_points[3];
    for (int i = 0; i < 3; i++) {
        Vec3d world_pos = triangle.v[i].position;
        Vec3d transformed = mat4x4_mul_vec3d(transform, world_pos);
        screen_points[i] = project_3d_to_2d(transformed, transform);
    }

    Color color = {255, 255, 255, 255};  // White wireframe
    for (int i = 0; i < 3; i++) {
        int j = (i + 1) % 3;
        draw_line_bresenham(
            (int)screen_points[i].x, (int)screen_points[i].y,
            (int)screen_points[j].x, (int)screen_points[j].y,
            color
        );
    }
}