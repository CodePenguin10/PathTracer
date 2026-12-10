#pragma once
#include <glm/glm.hpp>

struct Ray
{
	glm::vec3 origin;
	glm::vec3 direction;

	Ray() = default;
	Ray(const glm::vec3& origin, const glm::vec3& direction) : origin{ origin }, direction{ direction } {}

	const glm::vec3& GetOrigin() const { return origin; }
	const glm::vec3& GetDirection() const { return direction; }

	glm::vec3 at(float t) const { return *this * t; }
	glm::vec3 operator * (float t) const { return origin + (direction * t); }
};