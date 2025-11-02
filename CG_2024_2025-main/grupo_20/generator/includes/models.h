#include <vector>
#include "points.h"
#include <string>

std::vector<Point> coneGenerator(float radius, float height, int slices, int stacks);
std::vector<Point> planeGenerator (int size, int division);
std::vector<Point> boxGenerator(float size, int divisions);
std::vector<Point> sphereGenerator(float radius, int slices, int stacks);
std::vector<Point> torusGenerator(float inner_radius, float outer_radius, int slices, int stacks);