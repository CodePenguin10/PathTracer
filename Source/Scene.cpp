#include "Scene.h"
#include "Object.h"
#include "FrameBuffer.h"
#include "Camera.h"
#include "Ray.h"
#include "Random.h"

void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples)
{
	// make sure there is at least one sample
	numSamples = glm::max<size_t>(1, numSamples);

	for (int y = 0; y < framebuffer.GetHeight(); y++)
	{
		for (int x = 0; x < framebuffer.GetWidth(); x++)
		{
			// accumulate the color contributions for this pixel
			glm::vec3 color{ 0.0f, 0.0f, 0.0f };
			for (size_t i = 0; i < numSamples; i++)
			{
				// get a random location within the pixel for this sample
				glm::vec2 offset{ Random::GetFloat(), Random::GetFloat() };

				// convert pixels to normalized uv coordinates
				float u = (x + 0.5f) / framebuffer.GetWidth();
				float v = 1 - ((y + 0.5f) / framebuffer.GetHeight());
				glm::vec2 uv{ u, v };

				// generate ray from camera through viewport
				Ray ray = camera.GetRay(uv);

				// get color from ray
				color += Trace(ray, 5);
			}

			// average the accumulated sample colors
			color /= (float)numSamples;
			// set the framebuffer pixel
			framebuffer.SetPixel(x, y, color);
		}
	}
}


glm::vec3 Scene::Trace(const Ray& ray, size_t depth)
{
	if (depth == 0) return { 0.0f, 0.0f, 0.0f };

	// find the closest object intersected by this ray
	HitRecord record;
	bool hit = false;
	float closest = std::numeric_limits<float>::infinity();

	for (auto& object : m_objects)
	{
		if (object->Hit(ray, 0.01f, closest, record))
		{
			closest = record.t;
			hit = true;
		}
	}

	// get color from ray
	if (hit)
	{
		glm::vec3 attenuation;
		Ray scatter;

		if (record.material->Scatter(ray, record, attenuation, scatter))
			return attenuation * Trace(scatter, depth - 1);

		return record.material->GetEmission();
	}

	return GetSkyColor(ray);
}

void Scene::AddObject(std::unique_ptr<Object> object)
{
	m_objects.push_back(std::move(object));
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
	glm::vec3 direction = glm::normalize(ray.direction);

	float t = (direction.y + 1.0f) * 0.5f;

	glm::vec3 white{ 1.0f, 1.0f, 1.0f };
	glm::vec3 blue{ 0.0f, 0.25f, 1.0f };

	return glm::mix(white, blue, t);
}
