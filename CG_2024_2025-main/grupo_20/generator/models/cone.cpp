#include <vector>
#define _USE_MATH_DEFINES
#include <math.h>


#include "points.h"
#include "models.h"
struct Polar {
	float radius, alpha;
};

static float polar2carX(Polar p) {
	return p.radius * sin(p.alpha);
}

static float polar2carZ(Polar p) {
	return p.radius * cos(p.alpha);
}

std::vector<Point> coneGenerator(float radius, float height, int slices, int stacks) {
	std::vector<Point> points;

	float y = 0.0;
	Polar p;
	Point pt;

	//base points
	for (int i = 0;i < slices;i++) {
		float a1 = (2 * M_PI / slices) * i;
		float a2 = (2 * M_PI / slices) * (i + 1);
		p.alpha = a1;
		p.radius = radius;

		pt = { polar2carX(p), y,polar2carZ(p) };
		points.push_back(pt);

		pt = { 0.0, y, 0.0 };
		points.push_back(pt);

		p.alpha = a2;
		pt = { polar2carX(p), y,polar2carZ(p) };
		points.push_back(pt);
	}

	//sides
	int n = 0;
	float next_radius;
	float stack_height = height / stacks;
	float current_radius;

	for (int i = 0; i < slices;i++) {
		float a1 = (2 * M_PI / slices) * i;
		float a2 = (2 * M_PI / slices) * (i + 1);

		current_radius = radius;
		//all stacks except top one
		for (int j = 0; j < stacks - 1;j++) {
			n = j + 1;
			next_radius = (float)(1.0 - ((float)n / stacks)) * radius;

			//first triangle
			p.alpha = a1;
			p.radius = current_radius;
			pt = { polar2carX(p), stack_height * j,polar2carZ(p) };
			points.push_back(pt);

			p.alpha = a2;
			pt = { polar2carX(p), stack_height * j,polar2carZ(p) };
			points.push_back(pt);

			p.alpha = a1;
			p.radius = next_radius;
			pt = { polar2carX(p), stack_height * n,polar2carZ(p) };
			points.push_back(pt);

			//second triangle

			//first point same as last one from previous triangle
			points.push_back(pt);

			p.alpha = a2;
			p.radius = current_radius;
			pt = { polar2carX(p), stack_height * j,polar2carZ(p) };
			points.push_back(pt);

			p.radius = next_radius;
			pt = { polar2carX(p), stack_height * n,polar2carZ(p) };
			points.push_back(pt);

			current_radius = next_radius;
		}
		//top stack
		p.alpha = a1;
		pt = { polar2carX(p), stack_height * n,polar2carZ(p) };
		points.push_back(pt);

		p.alpha = a2;
		pt = { polar2carX(p), stack_height * n,polar2carZ(p) };
		points.push_back(pt);

		pt = { 0.0, height, 0.0 };
		points.push_back(pt);
	}
	return points;
}