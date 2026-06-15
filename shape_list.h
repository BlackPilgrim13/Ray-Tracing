#ifndef SHAPE_LIST_H
#define SHAPE_LIST_H

#include "shape.h"
#include "ray_tracing.h"
#include <vector>

class shape_list : public shape {
public:
	std::vector<shared_ptr<shape>> objects;

	shape_list() {}
	shape_list(shared_ptr<shape> object) { add(object); }

	void clear() { objects.clear(); }
	void add(shared_ptr<shape> object) { objects.push_back(object); }

	bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
		double closest_hit = ray_t.max;
		hit_record temp_rec;
		bool any_hit = false;

		for (const auto& object : objects) {
			if (object->hit(r, interval(ray_t.min, closest_hit), temp_rec)) {
				any_hit = true;
				closest_hit = temp_rec.t;
				rec = temp_rec; 
			}
		}
		return any_hit;
	}
};

#endif