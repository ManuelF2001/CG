#include <vector>
#include <string>
#include "points.h"

struct BezierPatch {
	int tesselation_level;
	int n_patches;
	int n_control_points;
	std::vector<std::vector<int>> patch_indexes;
	std::vector<Point> control_points;
};


Point bernstein_poly(float t, Point p0, Point p1, Point p2, Point p3);
Point bezierpoint(float t, float tt, std::vector<int> indexes, std::vector<Point> control_points);
std::vector<Point> patch(std::string filename, int tesselation_level);