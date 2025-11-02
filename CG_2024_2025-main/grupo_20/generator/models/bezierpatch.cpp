#include <stdio.h>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

#include "points.h"
#include "bezierpatch.h"

//splits a string on the given delimeter
std::vector<std::string> split(const std::string& s, char delim) {
	std::vector<std::string> result;
	std::stringstream ss(s);
	std::string item;

	while (getline(ss, item, delim)) {
		result.push_back(item);
	}
	return result;
}


//prints for debugging
void printindex(std::vector<int> a) {
	for (int i = 0;i < a.size();i++) {
		printf(" %d", a[i]);
	}
}

//printing a point (for debugging)
static void printPoint(Point p) {
	printf("(%f,%f,%f)\n", p.x, p.y, p.z);
}

void printPatch(BezierPatch p) {
	printf("Tesselation level: %d\n", p.tesselation_level);
	printf("Number of patches: %d\n", p.n_patches);
	for (int i = 0;i < p.n_patches;i++) {
		printf("Patch %d:", i+1);
		printindex(p.patch_indexes[i]);
		printf("\n");
	}
	printf("Number of control points: %d\nControl Points:\n", p.n_control_points);
	for (int i = 0;i < p.n_control_points;i++) {
		printPoint(p.control_points[i]);
	}
}

//creates the point in the bezier curve in instant t based in 4 points
Point bernstein_poly(float t, Point p0, Point p1, Point p2, Point p3) {
	float b0_3, b1_3, b2_3, b3_3, x, y, z;
	Point pt;

	//bernstein polynomials
	b0_3 = pow((1 - t), 3);
	b1_3 = 3 * t * pow((1 - t), 2);
	b2_3 = 3 * t * t * (1 - t);
	b3_3 = pow(t, 3);

	x = p0.x * b0_3 + p1.x * b1_3 + p2.x * b2_3 + p3.x * b3_3;
	y = p0.y * b0_3 + p1.y * b1_3 + p2.y * b2_3 + p3.y * b3_3;
	z = p0.z * b0_3 + p1.z * b1_3 + p2.z * b2_3 + p3.z * b3_3;

	pt = { x, y, z };
	
	return pt;
}

//creates a point in the bezier curve
Point bezierpoint(float v, float u, std::vector<int> indexes, std::vector<Point> control_points) {
	Point points_acumulator[4];
	Point pt;
	std::vector<Point> current_curve;
	int j = 0;
	for (int i = 0;i < 16;i++) {
		pt = { control_points[indexes[i]].x, control_points[indexes[i]].y, control_points[indexes[i]].z };
		points_acumulator[j] = pt;
		if (j == 3) {
			current_curve.push_back(bernstein_poly(v, points_acumulator[0], points_acumulator[1], points_acumulator[2], points_acumulator[3]));
			j = 0;
		}
		else
			j++;
	}
	pt = bernstein_poly(u, current_curve[0], current_curve[1], current_curve[2], current_curve[3]);
	return pt;
}

BezierPatch parse_patch_file(std::string filename, int tesselation_level) {
	std::ifstream file;
	file.exceptions(std::ifstream::badbit);
	BezierPatch bp;
	try {
		file.open(filename);
		std::string line;
		int n_patches, n_control_points;
		std::vector<std::vector<int>> patch_indexes;		//array of arrays of ints containing indexes of control points for each patch
		std::vector<Point> control_points;			//array of control points for the patch

		getline(file, line);
		n_patches = atoi(line.c_str());
		for (int i = 0;i < n_patches;i++) {		//for each patch get the indexes of the control points
			getline(file, line);
			std::vector<int> indexes;
			std::vector<std::string> indexes_string = split(line, ',');
			for (int j = 0;j < 16;j++) {
				indexes.push_back(atoi(indexes_string[j].c_str()));
			}
			patch_indexes.push_back(indexes);
		}

		getline(file, line);
		n_control_points = atoi(line.c_str());
		for (int i = 0;i < n_control_points;i++) {
			Point pt;
			float x, y, z;
			getline(file, line);
			std::vector<std::string> points_string = split(line, ',');
			x = atof(points_string[0].c_str());
			y = atof(points_string[1].c_str());
			z = atof(points_string[2].c_str());
			pt = { x, y, z };
			control_points.push_back(pt);
		}



		bp.tesselation_level = tesselation_level;
		bp.n_patches = n_patches;
		bp.n_control_points = n_control_points;
		bp.patch_indexes = patch_indexes;
		bp.control_points = control_points;

		//printPatch(bp);
		
		file.close();
	}
	catch (const std::ifstream::failure& e) {
		std::cout << "Exception opening/reading file";
	}

	return bp;
}
//applies patch
std::vector<Point> patch(std::string filename, int tesselation_level) {
	std::vector<Point> output;
	BezierPatch bp = parse_patch_file(filename, tesselation_level);
	float delta = 1.0f / tesselation_level;
	for (int i = 0;i < bp.n_patches;i++) {
		for (float v = 0;v < 1;v += delta) {
			for (float u = 0;u < 1;u += delta) {
				float v2 = v + delta;
				float u2 = u + delta;
				Point pt1, pt2, pt3, pt4;
				pt1 = bezierpoint(v, u, bp.patch_indexes[i], bp.control_points);
				pt2 = bezierpoint(v, u2, bp.patch_indexes[i], bp.control_points);
				pt3 = bezierpoint(v2, u, bp.patch_indexes[i], bp.control_points);
				pt4 = bezierpoint(v2, u2, bp.patch_indexes[i], bp.control_points);

				//triangles
				output.push_back(pt1);
				output.push_back(pt3);
				output.push_back(pt4);

				output.push_back(pt1);
				output.push_back(pt4);
				output.push_back(pt2);
			}
		}
	}
	return output;
}