#include <iostream>
#include <vector>
#include <fstream>
#include <string>

#define _USE_MATH_DEFINES
#include <math.h>

#include "includes/points.h"
#include "includes/models.h"
#include "includes/bezierpatch.h"

//auxiliary functions

//printing a point (for debugging)
static void printPoint(Point p) {
	printf("(%f,%f,%f)\n", p.x, p.y, p.z);
}

int main(int argc, char* argv[])
{

	if (argc < 5) {
		printf("ERROR: %d arguments passed", argc);
		return 0;
	}

	std::string filename;
	std::string models_location = "../../models_generated/";
	std::string patches_location = "../../patches/";
	std::string model = argv[1];

	std::vector<Point> points;

	if (model == "plane") {
		if (argc != 5) {
			printf("Wrong amount of arguments passed.\n");
			printf("Please use the following template: plane length #ofdivisions outputfilename.");
			return 0;
		}

		else {
			int length = std::stod(argv[2]);
			int divisions = std::stod(argv[3]);
			filename = std::string(argv[4]);

			std::string full = models_location + filename;
			
			points = planeGenerator(length, divisions);

			std::ofstream myplane;
			myplane.open(full);

			for (int i = 0;i < points.size();i++) {
				myplane << std::fixed << points[i].x << "," << points[i].y << "," << points[i].z << "\n";
				//printPoint(points[i]);
			}
			myplane.close();

			return 0;
		}
	}

	else if (model == "box") {
		if (argc != 5) {
			printf("Wrong amount of arguments passed.\n");
			printf("Please use the following template: box length #ofdivisions outputfilename.");
			return 0;
		}

		else {
			int length = std::stod(argv[2]);
			int divisions = std::stod(argv[3]);
			filename = std::string(argv[4]);

			std::string full = models_location + filename;

			points = boxGenerator(length, divisions);

			std::ofstream myfile;
			myfile.open(full);

			for (int i = 0;i < points.size();i++) {
				myfile << std::fixed << points[i].x << "," << points[i].y << "," << points[i].z << "\n";
				//printPoint(points[i]);
			}
			myfile.close();
			return 0;
		}
	}

	else if (model == "sphere") {
		if (argc != 6) {
			printf("Wrong amount of arguments passed.\n");
			printf("Please use the following template: sphere radius #ofslices #ofstacks outputfilename.");
			return 0;
		}

		else {
			float radius = std::stof(argv[2]);
			int slices = std::stod(argv[3]);
			int stacks = std::stod(argv[4]);
			filename = std::string(argv[5]);

			std::string full = models_location + filename;

			points = sphereGenerator(radius, slices, stacks);

			std::ofstream myfile;
			myfile.open(full);

			for (int i = 0;i < points.size();i++) {
				myfile << std::fixed << points[i].x << "," << points[i].y << "," << points[i].z << "\n";
				//printPoint(points[i]);
			}
			myfile.close();
			return 0;
		}
	}

	else if (model == "cone") {
		if (argc != 7) {
			printf("Wrong amount of arguments passed.\n");
			printf("Please use the following template: cone radius height #ofslices #ofstacks outputfilename.");
			return 0;
		}
		else {
			float radius = std::stof(argv[2]);
			float height = std::stof(argv[3]);
			int slices = std::stod(argv[4]);
			int stacks = std::stod(argv[5]);
			filename = std::string(argv[6]);

			std::string full = models_location + filename;

			points = coneGenerator(radius, height, slices, stacks);

			std::ofstream myfile;
			myfile.open(full);

			for (int i = 0;i < points.size();i++) {
				myfile << std::fixed << points[i].x << "," << points[i].y << "," << points[i].z << "\n";
				//printPoint(points[i]);
			}
			myfile.close();
			return 0;
		
		}
	}
	else if (model == "torus") {
		if (argc != 7) {
			printf("Wrong amount of arguments passed.\n");
			printf("Please use the following template: torus inner_radius outer_radius #ofslices #ofstacks outputfilename.");
			return 0;
		}
		else {
			float inner_radius = std::stof(argv[2]);
			float outer_radius = std::stof(argv[3]);
			int slices = std::stod(argv[4]);
			int stacks = std::stod(argv[5]);
			filename = std::string(argv[6]);

			std::string full = models_location + filename;

			points = torusGenerator(inner_radius, outer_radius, slices, stacks);

			std::ofstream myfile;
			myfile.open(full);

			for (int i = 0;i < points.size();i++) {
				myfile << std::fixed << points[i].x << "," << points[i].y << "," << points[i].z << "\n";
				//printPoint(points[i]);
			}
			myfile.close();
			return 0;
		}
	}
	else if (model == "patch") {
		if (argc != 5) {
			printf("Wrong amount of arguments passed.\n");
			printf("Please use the following template: patch patch_filename tesselation_level output_filename.");
			return 0;
		}
		
		filename = std::string(argv[2]);
		int tesselation_level = std::stod(argv[3]);
		if (tesselation_level == 0) {
			printf("Invalid Tesselation level. Please insert a value above 0.\n");
			return 0;
		}
		std::string output_file = std::string(argv[4]);
		std::string full_input = patches_location + filename;
		std::string full_ouput = models_location + output_file;

		points = patch(full_input, tesselation_level);

		std::ofstream myfile;
		myfile.open(full_ouput);

		for (int i = 0;i < points.size();i++) {
			myfile << std::fixed << points[i].x << "," << points[i].y << "," << points[i].z << "\n";
			//printPoint(points[i]);
		}

		myfile.close();
		return 0;
	}
}