#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>

#include "math3d.h"
#include "header.h"
#include "renderer.h"
#include "objects.h"

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 360
#define SDL_WINDOW_POS_X (1920 - SCREEN_WIDTH)/2
#define SDL_WINDOW_POS_Y (1080 - SCREEN_HEIGHT)/2


// rgb color structure

//  typedef struct {
//      uint8_t r, g, b, a;  >> went to the renderer.h
//  } Color;


// Framebuffer definition
// Basicly will be the image on our screen
// that we will draw on
Color framebuffer[SCREEN_HEIGHT][SCREEN_WIDTH];

bool initSDL(SDL_Window** window, SDL_Renderer** renderer) {

    // Initialize SDL
    // We will be using SDL for multiplatform compatibility

    if (SDL_Init(SDL_INIT_VIDEO) < 0) { // SDL_Init returns 0 on success and a negative error code on failure
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError()); // and SDL_GetError returns a string with the last error that occurred
        return false;
    }

    *window = SDL_CreateWindow(
        // Basically creates a window with the given parameters
        "3to2D", // This is the window title
        SDL_WINDOW_POS_X, // X position of the window.| if we want it centered we can use SDL_WINDOWPOS_CENTERED
        SDL_WINDOW_POS_Y, // Y position of the window.| but we calculated it when defining the constant
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        SDL_WINDOW_SHOWN // Flags (we want it to be shown)
    );

    if (*window == NULL) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        return false;
        // After the creation of the window we check if it was created successfully
    }

    *renderer = SDL_CreateRenderer(*window, -1, SDL_RENDERER_ACCELERATED);
    // -1 means we want to initialize the first rendering driver that compatible with the flags we set
    // SDL_RENDERER_ACCELERATED means we want to use hardware acceleration (GPU)
    // If desired we can use SDL_RENDERER_SOFTWARE to use software rendering (CPU)

    if (*renderer == NULL) {
        printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        return false;
        // After the creation of the renderer we check if it was created successfully
    }

    return true;
    // If everything went well and didn't hooked by any condition we return true
}

// Paints the frambuffer(window) with a single color (clears it)
void clearFramebuffer(Color color) {
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            framebuffer[y][x] = color;
        }
    }
}

// Draws pixel to framebuffer(window) at (x,y) position with given color
void putPixel(int x, int y, Color color) {
    if (x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT) {
        framebuffer[y][x] = color;
    }
}

void renderToScreen(SDL_Renderer* renderer) {

    // That's where we put our framebuffer data to render it on the screen
    // Create texture matching our framebuffer format
    SDL_Texture* texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA32,
        SDL_TEXTUREACCESS_STREAMING,
        SCREEN_WIDTH,
        SCREEN_HEIGHT
    );

    // Update texture with framebuffer data
    SDL_UpdateTexture(texture, NULL, framebuffer, SCREEN_WIDTH * sizeof(Color));
    // NULL here means we want to update the entire texture
    // If we wanted to update only a part of it we would provide a SDL_Rect with the area to update

    // Copy to renderer
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    // NULL here means we want to copy the entire texture to the entire rendering target
    // If we wanted to copy only a part of the texture or to a specific area of the rendering target
    // we would provide SDL_Rects with the source and destination areas

    // Cleanup texture to avoid memory leaks
    SDL_DestroyTexture(texture);
}

// Cleanup SDL
// Frees resources(to prevent memory leaks) and quits SDL
void cleanupSDL(SDL_Window* window, SDL_Renderer* renderer) {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int main() {

    // Initializing with NULL pointers later to be filled by initSDL function
    SDL_Window* window = NULL;
    SDL_Renderer* renderer = NULL;

    // Initialize SDL, window and renderer
    // If it fails we exit with error code 1
    if (!initSDL(&window, &renderer)) {
        return 1;
    }

    // Create a cube
    Triangle3D cube[12];
    create_cube(cube, 2.0f);

    // Camera setup
    Vec3d camera_pos = {0.0f, 0.0f, -5.0f};

    // Create transformation matrices
    Mat4x4 model = mat4x4_rotation_y(0.0f);
    Mat4x4 view = mat4x4_translation(-camera_pos.x, -camera_pos.y, -camera_pos.z);
    Mat4x4 projection = mat4x4_perspective(
        3.14159f / 3.0f,  // 60 degree FOV
        (float)SCREEN_WIDTH / SCREEN_HEIGHT,
        0.1f, 100.0f
    );

    // Combine matrices: model * view * projection
    Mat4x4 view_proj = mat4x4_mul(view, projection);
    Mat4x4 mvp = mat4x4_mul(model, view_proj);

    bool running = true;
    SDL_Event event; // Event variable to handle events like keyboard and mouse input
    float rotation_angle = 0.0f;

    Color black = {0, 0, 0, 255};
    Color white = {255, 255, 255, 255};

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    running = false;
                }
            }
            // Quitting conditions
            // If the user clicks the close button or presses the ESC key we set running to false
        }

        // Clear framebuffer and depth buffer
        clearFramebuffer(black);
        clear_depth_buffer();

        // Update rotation
        rotation_angle += 0.001f;
        model = mat4x4_rotation_y(rotation_angle);
        mvp = mat4x4_mul(model, view_proj);

        // Render cube
        for (int i = 0; i < 12; i++) {
            draw_triangle_3d_wireframe(cube[i], mvp);
        }

        // Now render to screen
        SDL_RenderClear(renderer); // Clear the renderer
        renderToScreen(renderer);  // Render our framebuffer to the screen
        SDL_RenderPresent(renderer); // Present the rendered frame to the screen

        // Cap at ~60 fps
        SDL_Delay(16);
    }

    cleanupSDL(window, renderer);
    return 0;
}
