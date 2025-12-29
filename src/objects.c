#include "objects.h"

void create_cube(Triangle3D* triangles, float size) {

    float s = size / 2.0f;

    Vec3d vertices[8] = {
        {-s, -s, -s}, { s, -s, -s}, { s,  s, -s}, {-s,  s, -s},
        {-s, -s,  s}, { s, -s,  s}, { s,  s,  s}, {-s,  s,  s}
    };

    // Cube triangles (12 triangles = 2 per face)
    int indices[12][3] = {

        // Back face
        {0, 1, 2}, {0, 2, 3},
        // Front face
        {4, 6, 5}, {4, 7, 6},
        // Left face
        {0, 3, 7}, {0, 7, 4},
        // Right face
        {1, 5, 6}, {1, 6, 2},
        // Top face
        {3, 2, 6}, {3, 6, 7},
        // Bottom face
        {0, 4, 5}, {0, 5, 1}
    };

    // Colors for each face
    int colors[6] = {
        COLOR_RED,     // Back
        COLOR_GREEN,   // Front
        COLOR_BLUE,    // Left
        COLOR_YELLOW,  // Right
        COLOR_PURPLE,  // Top
        COLOR_CYAN     // Bottom
    };

    // Create triangles
    for (int face = 0; face < 6; face++) {
        for (int tri = 0; tri < 2; tri++) {
            int idx = face * 2 + tri;

            for (int vert = 0; vert < 3; vert++) {
                int vertex_idx = indices[idx][vert];
                triangles[idx].v[vert].position = vertices[vertex_idx];
                triangles[idx].v[vert].color = colors[face];
            }
        }
    }
}