#ifndef SPHERE_H
#define SPHERE_H

#include "ray_tracing.h"
#include "shape.h"
#include "material.h"

class sphere : public shape {
private:
	point3 centre;
	double radius;
	shared_ptr<material> mat; 

public:
	sphere (const point3& centre, double radius, shared_ptr<material> mat) : centre(centre), radius(std::fmax(0, radius)), mat(mat) {}

	bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
		vec3 cq = centre - r.origin();
		auto a = (r.direction()).length_squared();
		auto h = dot(r.direction(), cq);
		auto c = cq.length_squared() - radius * radius;
		auto discriminant = h * h - a * c;

		if (discriminant < 0) return false;

		auto root = (h - std::sqrt(discriminant)) / a;
		if (!ray_t.surrounds(root)) {
			root = (h + std::sqrt(discriminant)) / a; 
			if (!ray_t.surrounds(root)) {
				return false; 
			}
		}

		rec.t = root;
		rec.p = r.at(rec.t);
		vec3 outward_normal = (rec.p - centre) / radius;
		rec.set_face_normal(r, outward_normal);
		rec.mat = mat;

		return true; 
	} 
};

#endif
