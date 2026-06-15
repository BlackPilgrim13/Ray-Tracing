#ifndef MATERIAL_H
#define MATERIAL_H

#include "ray_tracing.h"

class material {
public:
	virtual ~material() = default;
	
	virtual bool scatter(const ray& r_in, const hit_record& rec, colour& attenuation, ray& scattered) const {
		return false; 
	}
};

class lambertian : public material {
private:
	colour albedo; 

public:
	lambertian (const colour& albedo) : albedo(albedo) {}

	bool scatter(const ray& r_in, const hit_record& rec, colour& attenuation, ray& scattered) const override {
		vec3 scatter_direction = rec.normal + random_unit_vector();
		if (scatter_direction.near_zero()) scatter_direction = rec.normal;
		scattered = ray(rec.p, scatter_direction);
		attenuation = albedo; 
		return true; 
	}
};

class metal : public material {
private:
	colour albedo;
	double fuzz; 

public:
	metal (const colour& albedo, double fuzz) : albedo(albedo), fuzz(fuzz < 1 ? fuzz : 1) {}

	bool scatter(const ray& r_in, const hit_record& rec, colour& attenuation, ray& scattered) const override {
		vec3 reflect_direction = reflect(r_in.direction(), rec.normal);
		reflect_direction = unit_vector(reflect_direction) + fuzz * random_unit_vector(); 
		scattered = ray(rec.p, reflect_direction);
		attenuation = albedo;
		return dot(scattered.direction(), rec.normal) > 0; 
	}
};

class dielectric : public material {
private: 
	double refractive_index; 

	static double reflectance(double cosine, double ri) {
		double r = (1 - ri) / (1 + ri);
		return r * r + (1 - r * r) * std::pow((1 - cosine), 5); 
	}

public:
	dielectric(double refractive_index) : refractive_index(refractive_index) {}

	bool scatter(const ray& r_in, const hit_record& rec, colour& attenuation, ray& scattered) const override {
		attenuation = colour(1.0, 1.0, 1.0);
		double ri = rec.front_face ? (1.0 / refractive_index) : refractive_index;

		vec3 unit_direction = unit_vector(r_in.direction());
		double cos_theta = std::fmin(-dot(unit_direction, rec.normal), 1.0); 
		double sin_theta = std::sqrt(std::fabs(1 - cos_theta * cos_theta)); 

		bool cannot_refract = ri * sin_theta > 1.0; 
		vec3 direction; 

		if (cannot_refract || reflectance(cos_theta, ri) > random_double()) {
			direction = reflect(unit_direction, rec.normal); 
		}
		else {
			direction = refract(unit_direction, rec.normal, ri); 
		}

		scattered = ray(rec.p, direction);
		return true; 
	}
};

#endif