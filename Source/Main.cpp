#include "Renderer.h"
#include "Ray.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Scene.h"
#include "Sphere.h"
#include "Plane.h"

#include <cstdlib>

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
    Scene scene;

    // create materials
    std::shared_ptr<Material> red_material = std::make_shared<Lambertian>(glm::vec3{ 1, 0, 0 });
    std::shared_ptr<Material> green_material = std::make_shared<Lambertian>(glm::vec3{ 0, 1, 0 });
    std::shared_ptr<Material> blue_material = std::make_shared<Lambertian>(glm::vec3{ 0, 0, 1 });
    std::shared_ptr<Material> cyan_material = std::make_shared<Lambertian>(glm::vec3{ 0, 1, 1 });
    std::shared_ptr<Material> yellow_material = std::make_shared<Lambertian>(glm::vec3{ 1, 1, 0 });
    std::shared_ptr<Material> metal_material = std::make_shared<Metal>(glm::vec3{ 1, 1, 1 }, 0.2f);
    std::shared_ptr<Material> white_material = std::make_shared<Lambertian>(glm::vec3{ 1, 1, 1 });
    std::shared_ptr<Material> black_material = std::make_shared<Lambertian>(glm::vec3{ 0, 0, 0 });

    // create dielectric materials
    auto glassMaterial = std::make_shared<Dielectric>(glm::vec3{ 1.0f, 1.0f, 2.0f }, 2.5f);
    auto coloredGlassMaterial = std::make_shared<Dielectric>(glm::vec3{ 0.5f, 0.8f, 1.0f }, 1.3f);
    auto yellowGlassMaterial = std::make_shared<Dielectric>(glm::vec3{ 2.0f, 2.0f, 0.5f }, 1.5f);

    // create emissive materials
    auto whiteLightMaterial = std::make_shared<Emissive>(glm::vec3{ 1.0f, 1.0f, 1.0f }, 4.0f);
    auto redLightMaterial = std::make_shared<Emissive>(glm::vec3{ 2.0f, 0.0f, 0.0f }, 3.0f);

    // add ground materials
    auto groundMaterial = std::make_shared<Lambertian>(glm::vec3{ 0.5f, 0.5f, 0.5f });

    // add ground objects
    scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0.0f, -2.0f, 0.0f }, glm::vec3{ 0.0f, 1.0f, 0.0f }, groundMaterial));

    // add emissive objects
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 3.0f, 3.0f, -3.0f }, 1.5f, whiteLightMaterial));

    // add dielectric objects
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -3.0f, 0.0f, -3.0f }, 2.0f, glassMaterial));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2.0f, 0.0f, 2.0f }, 1.5f, coloredGlassMaterial));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -0.5f, -1.25f, -3.0f }, 0.5f, yellowGlassMaterial));

    // add metal objects
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 1.0f, 0.0f, -5.0f }, 1.5f, metal_material));


    // add scene objects
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2.0f, -1.5f, -3.0f }, 0.5f, blue_material));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -1.0f, 1.0f, -5.0f }, 1.5f, red_material));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 10.0f, 2.0f, -8.0f }, 2.0f, green_material));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 3.0f, -0.5f, -3.5f }, 0.75f, cyan_material));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, 3.0f, -5.5f }, 1.0f, yellow_material));






    // render the scene into the framebuffer
    scene.Render(framebuffer, camera, 50);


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
        //framebuffer.Clear();

        // Upload the pixel data to the SDL texture.
        framebuffer.Update();

        // Display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}