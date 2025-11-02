#include <vector>
#define _USE_MATH_DEFINES
#include <math.h>


#include "points.h"
#include "models.h"
#include "spherical.h"

std::vector<Point> sphereGenerator(float radius, int slices, int stacks) {
	std::vector<Point> points;
	Spherical s;
	s.radius = radius;
	Point pt;

	for (int i = 0;i < stacks;i++) {
		float b1 = (M_PI / 2) - (M_PI / stacks) * i;
		float b2 = (M_PI / 2) - (M_PI / stacks) * (i+1);

		for (int j = 0;j < slices;j++) {
			float a1 = (2 * M_PI / slices) * j;
			float a2 = (2 * M_PI / slices) * (j + 1);

			//1st Triangle
			s.alpha = a1;
			s.beta = b1;
			pt = { spherical2carX(s), spherical2carY(s), spherical2carZ(s) };
			points.push_back(pt);

			s.beta = b2;
			pt = { spherical2carX(s), spherical2carY(s), spherical2carZ(s) };
			points.push_back(pt);

			s.alpha = a2;
			s.beta = b1;
			pt = { spherical2carX(s), spherical2carY(s), spherical2carZ(s) };
			points.push_back(pt);

			//2nd Triangle
			s.alpha = a1;
			s.beta = b2;
			pt = { spherical2carX(s), spherical2carY(s), spherical2carZ(s) };
			points.push_back(pt);

			s.alpha = a2;
			pt = { spherical2carX(s), spherical2carY(s), spherical2carZ(s) };
			points.push_back(pt);

			s.beta = b1;
			pt = { spherical2carX(s), spherical2carY(s), spherical2carZ(s) };
			points.push_back(pt);
		}
	}

	return points;
}