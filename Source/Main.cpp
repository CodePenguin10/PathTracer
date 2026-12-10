#include "Renderer.h"
#include "Ray.h"
#include "Framebuffer.h"
#include "Camera.h"

#include <cstdlib>

glm::vec3 RayColor(const Ray& ray)
{
    // TODO: Normalize the ray direction.

    // TODO: Remap the vertical direction to a range of 0 to 1.

    // TODO: Define the white and sky blue colors.

    // TODO: Return the interpolated color.

    return glm::vec3{ 0.0f };
}

int main(int argc, char* argv[])
{
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;

    constexpr float ASPECT_RATIO = (float)WIDTH / HEIGHT;

    Renderer renderer;
    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);
    Camera camera(ASPECT_RATIO);


    bool quit = false;

    while (!quit)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                quit = true;

            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.scancode == SDL_SCANCODE_ESCAPE)
                quit = true;
        }

        if (quit)
            break;

        // Clear the framebuffer to black.
        framebuffer.Clear();

        // Generate randomly positioned white pixels.
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                // TODO: Convert pixel coordinates to UV coordinates.

                // TODO: Generate a ray using the camera.
                camera.GetRay();

                // TODO: Calculate the color returned by the ray.

                // TODO: Set the framebuffer pixel to the color.
            }
            framebuffer.SetPixel(
                std::rand() % WIDTH,
                std::rand() % HEIGHT,
                glm::vec3(1.0f)
            );
        }

        // Upload the pixel data to the SDL texture.
        framebuffer.Update();

        // Display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}