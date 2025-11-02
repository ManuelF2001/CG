//
// Created by rubenoliveira on 22/02/25.
//

#ifndef GRUPO_20_FILE_H
#define GRUPO_20_FILE_H

#include <vector>
#include <tinyxml2.h>
#include <string>
#include "points.h"
using namespace std;

struct Curve {
    vector<Point> control_points;
};

struct Position {
    float x, y, z;
};

struct LookAt {
    float x, y, z;
};

struct Up {
    float x, y, z;
};

struct Projection {
    float fov, near, far;
};

struct Model {
    string file;
    vector<Point> points;
    float r;
    float g;
    float b;
};

struct Rotation{
    float time;
    float angle = 0;
    int x, y, z;
};

struct Translation{
    float x, y, z;
    float time;
    bool aligned;
    Curve c;
};

struct Scale {
    float x, y, z;
};

struct Transformation{
    string type;
    Rotation r;
    Translation t;
    Scale s;
};

struct Camera {
    Position p;
    Up up1;
    LookAt l;
    Projection pj;
};

struct Group {
    string name;
    vector<Group> subgroups;
    vector<Model> models;
    vector<Transformation> transf;
};

struct Scene {
    int width = 800, height = 600;  // Default values
    Camera cameras;
    Group g;
};


bool readfile(const string& caminhoArquivo, Scene& cena);

#endif //GRUPO_20_FILE_H
