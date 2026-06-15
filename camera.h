#ifndef CAMERA_H
#define CAMERA_H

#include "ray_tracing.h"
#include "shape.h"

class camera {
public:
	double aspect_ratio = 1.0;
	int image_width = 100;
	int samples_per_pixel = 10; 
	int max_depth = 10; 
	
	double vfov = 90;
	point3 lookfrom = point3(0, 0, 0);
	point3 lookat = point3(0, 0, -1);
	vec3 vup = vec3(0, 1, 0);

	double defocus_angle = 0;
	double focus_dist = 10; 

	void render(const shape& world) {
		initialize();

		std::cout << "P3 \n" << image_width << " " << image_height << "\n255\n";

		for (int i = 0; i < image_height; i++) {
			std::clog << "\rScanlines remaining: " << image_height - i << " " << std::flush;
			for (int j = 0; j < image_width; j++) {
				colour pixel_colour(0, 0, 0);
				for (int k = 0; k < samples_per_pixel; k++) {
					ray r = get_ray(i, j);
					pixel_colour += ray_colour(r, max_depth, world); 
				}
				write_colour(std::cout, pixel_colour * pixel_samples); 
			}
		}
		std::clog << "\rFinished\n";
	}

private:
	int image_height;
	point3 centre;
	point3 pixel00_loc;
	vec3 pixel_delta_u;
	vec3 pixel_delta_v;
	double pixel_samples;
	vec3 u, v, w; 
	vec3 defocus_u, defocus_v; 

	void initialize() {
		image_height = int(image_width / aspect_ratio); 
		image_height = (image_height < 1) ? 1 : image_height;

		pixel_samples = 1.0 / samples_per_pixel; 

		centre = lookfrom; 

		auto theta = degrees_to_radians(vfov);
		auto viewport_height = 2 * focus_dist * std::tan(theta / 2);
		auto viewport_width = viewport_height * (double(image_width) / image_height);

		w = unit_vector(lookfrom - lookat);
		u = unit_vector(cross(vup, w)); 
		v = cross(w, u); 

		vec3 viewport_u = viewport_width * u;
		vec3 viewport_v = -viewport_height * v; 

		pixel_delta_u = viewport_u / image_width;
		pixel_delta_v = viewport_v / image_height;

		vec3 viewport_upper_left = centre - (focus_dist * w) - viewport_u / 2 - viewport_v / 2;
		pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

		double defocus_radius = focus_dist * std::tan(degrees_to_radians(defocus_angle / 2)); 
		defocus_u = defocus_radius * u;
		defocus_v = defocus_radius * v; 
	}

	ray get_ray(int i, int j) const {
		vec3 offset = sample_square();
		point3 pixel_sample = pixel00_loc + (j + offset.x()) * pixel_delta_u + (i + offset.y()) * pixel_delta_v;

		point3 ray_origin = (defocus_angle <= 0) ? centre : defocus_disc_sample();
		vec3 ray_direction = pixel_sample - ray_origin;

		return ray(ray_origin, ray_direction);
	}

	vec3 sample_square() const {
		return vec3(random_double() - 0.5, random_double() - 0.5, 0);
	}

	point3 defocus_disc_sample() const {
		vec3 p = random_on_unit_disc(); 
		return centre + (p[0] * defocus_u) + (p[1] * defocus_v); 
	}

	colour ray_colour(const ray& r, int depth, const shape& world) const {
		hit_record rec;

		if (depth <= 0) {
			return colour(0, 0, 0);
		}
		if (world.hit(r, interval(0.0001, infinity), rec)) {
			ray scattered;
			colour attenuation; 
			if (rec.mat->scatter(r, rec, attenuation, scattered)) {
				return attenuation * ray_colour(scattered, depth - 1, world);
			}
			return colour(0, 0, 0); 
		}

		vec3 unit_direction = unit_vector(r.direction());
		auto a = 0.5 * (unit_direction.y() + 1.0);
		return (1 - a) * colour(1.0, 1.0, 1.0) + a * colour(0.5, 0.7, 1.0);
	}
};

#endif
