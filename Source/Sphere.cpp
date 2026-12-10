#include "Sphere.h"
#include "Intersection.h"
#include "Sphere.h"

bool Sphere::Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    float t;
    // Check ray intersection, returns true if ray intersects, t is distance to intersection
    if (!Intersection::RaySphere(ray, m_position, m_radius, tMin, tMax, t)) return false;

    // set hit parameters
    hit.t = t;
    hit.point = ray.at(t);
    hit.normal = (hit.point - m_position) / m_radius;
    hit.color = m_color;

    return true;
}
