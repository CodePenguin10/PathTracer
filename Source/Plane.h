#pragma once
#include "Object.h"

class Plane : public Object
{
public:
	Plane() = default;
	Plane(const glm::vec3& position, const glm::vec3& normal, const glm::vec3& color) :
		Object{ position, color },
		m_normal{ normal }
	{ }

	bool Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const override;

private:
	glm::vec3 m_center{ 0.0f };
	glm::vec3 m_normal{ 0.0f, 1.0f, 0.0f };
};