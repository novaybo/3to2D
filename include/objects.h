#ifndef OBJECTS_H
#define OBJECTS_H

#include "math3d.h"

// Define colors
#define COLOR_RED    0xFF0000
#define COLOR_GREEN  0x00FF00
#define COLOR_BLUE   0x0000FF
#define COLOR_YELLOW 0xFFFF00
#define COLOR_PURPLE 0xFF00FF
#define COLOR_CYAN   0x00FFFF
#define COLOR_WHITE  0xFFFFFF

// Create a cube with 12 triangles (2 per face)
void create_cube(Triangle3D* triangles, float size);

#endif