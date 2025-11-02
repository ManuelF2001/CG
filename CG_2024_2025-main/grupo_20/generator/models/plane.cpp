#include "points.h"
#include "models.h"

std::vector<Point> planeGenerator(int size, int divisions) {
	Point p;

	std::vector<Point> points;



	float step = static_cast<float>(size) / divisions;
	float half = static_cast<float>(size) / 2;
	float y = 0.0;
	for (int i = 0; i < divisions; i++) {
		for (int j = 0; j < divisions; j++) {
			float x0 = -half + i * step;
			float x1 = x0 + step;
			float z0 = -half + j * step;
			float z1 = z0 + step;

			//triangle 1
			p = { x1, y, z0 };
			points.push_back(p);
			p = { x0, y, z0 };
			points.push_back(p);
			p = { x0, y, z1 };
			points.push_back(p);

			//triangle 2
			p = { x1, y, z0 };
			points.push_back(p);
			p = { x0, y, z1 };
			points.push_back(p);
			p = { x1, y, z1 };
			points.push_back(p);
		}
	}
	return points;
}