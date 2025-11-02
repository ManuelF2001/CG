#include <stdio.h>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#ifdef __APPLE__
#include <GLUT/glew.h>
#include <GLUT/glut.h>
#else
#include <GL/glew.h>
#include <GL/glut.h>
#endif

#define _USE_MATH_DEFINES
#include <math.h>

#include "includes/points.h"
#include "includes/spherical.h"
#include "tinyxml2.h"
#include "includes/xmlReader.h"

using namespace tinyxml2;
using namespace std;

// Global variables
int mode = GL_LINE;
float posx = 0.0, posy = 0.0, posz = 0.0, angle = 0.0, anglex = 0.0, anglez = 0.0;
Spherical camPos = { M_PI_4, M_PI / 6, sqrt(90) };
Scene cena1;

// VBO related structures
struct VBOData {
    GLuint vertices;
    GLuint normals;
    GLuint texCoords;
    int vertexCount;
};

map<string, VBOData> vboMap;
vector<Point> catmullPoints;
float catmullTime = 0.0f;
bool drawCatmull = false;

// --- Catmull-Rom Functions ---
void multMatrixVector(float* m, float* v, float* res) {
    for (int j = 0; j < 4; ++j) {
        res[j] = 0;
        for (int k = 0; k < 4; ++k) {
            res[j] += v[k] * m[j * 4 + k];
        }
    }
}

void getCatmullRomPoint(float t, Point p0, Point p1, Point p2, Point p3, float* pos, float* deriv) {
    float m[4][4] = {
            {-0.5f, 1.5f, -1.5f, 0.5f},
            {1.0f, -2.5f, 2.0f, -0.5f},
            {-0.5f, 0.0f, 0.5f, 0.0f},
            {0.0f, 1.0f, 0.0f, 0.0f}
    };

    float T[4] = {t*t*t, t*t, t, 1};
    float Td[4] = {3*t*t, 2*t, 1, 0};

    float px[4] = {p0.x, p1.x, p2.x, p3.x};
    float py[4] = {p0.y, p1.y, p2.y, p3.y};
    float pz[4] = {p0.z, p1.z, p2.z, p3.z};

    float ax[4], ay[4], az[4];
    multMatrixVector(&m[0][0], px, ax);
    multMatrixVector(&m[0][0], py, ay);
    multMatrixVector(&m[0][0], pz, az);

    pos[0] = T[0]*ax[0] + T[1]*ax[1] + T[2]*ax[2] + T[3]*ax[3];
    pos[1] = T[0]*ay[0] + T[1]*ay[1] + T[2]*ay[2] + T[3]*ay[3];
    pos[2] = T[0]*az[0] + T[1]*az[1] + T[2]*az[2] + T[3]*az[3];

    deriv[0] = Td[0]*ax[0] + Td[1]*ax[1] + Td[2]*ax[2] + Td[3]*ax[3];
    deriv[1] = Td[0]*ay[0] + Td[1]*ay[1] + Td[2]*ay[2] + Td[3]*ay[3];
    deriv[2] = Td[0]*az[0] + Td[1]*az[1] + Td[2]*az[2] + Td[3]*az[3];
}

void getGlobalCatmullRomPoint(float gt, vector<Point> points, float* pos, float* deriv) {
    int pointCount = points.size();
    float t = gt * pointCount;
    int index = floor(t);
    t = t - index;

    int indices[4];
    indices[0] = (index + pointCount - 1) % pointCount;
    indices[1] = (indices[0] + 1) % pointCount;
    indices[2] = (indices[1] + 1) % pointCount;
    indices[3] = (indices[2] + 1) % pointCount;

    getCatmullRomPoint(t, points[indices[0]], points[indices[1]],
                       points[indices[2]], points[indices[3]], pos, deriv);
}

void renderCatmullRomCurve(vector<Point> points) {
    if (points.size() < 4) return;

    glBegin(GL_LINE_LOOP);
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow curve

    float pos[3], deriv[3];
    for (float gt = 0.0f; gt < 1.0f; gt += 0.01f) {
        getGlobalCatmullRomPoint(gt, points, pos, deriv);
        glVertex3f(pos[0], pos[1], pos[2]);
    }

    glEnd();
}

// VBO Functions
void createVBO(const string& filename, const vector<Point>& points) {
    VBOData vbo;

    // Create vertex buffer
    glGenBuffers(1, &vbo.vertices);
    glBindBuffer(GL_ARRAY_BUFFER, vbo.vertices);
    glBufferData(GL_ARRAY_BUFFER, points.size() * 3 * sizeof(float), &points[0], GL_STATIC_DRAW);

    // For simplicity, we're not using normals or texCoords in this example
    vbo.normals = 0;
    vbo.texCoords = 0;
    vbo.vertexCount = points.size();

    vboMap[filename] = vbo;
}

void drawVBO(const VBOData& vbo, float r, float g, float b) {
    glBindBuffer(GL_ARRAY_BUFFER, vbo.vertices);
    glVertexPointer(3, GL_FLOAT, 0, 0);

    glColor3f(r, g, b);
    glDrawArrays(GL_TRIANGLES, 0, vbo.vertexCount);
}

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

//loads a vector of points from a text file
void load_from_file(std::string filename, std::vector<Point>& pt) {
    std::ifstream file(filename);
    std::string line;
    while (getline(file, line)) {
        std::vector<std::string> coords = split(line, ',');
        Point p;
        p.x = stof(coords[0]);
        p.y = stof(coords[1]);
        p.z = stof(coords[2]);
        pt.push_back(p);
    }
    file.close();
}

// XML and Model Loading (updated for VBOs)
void loadGroupModels(Group g) {
    string models_location = "../../models_generated/";

    if (g.models.size() > 0) {
        for (int i = 0; i < g.models.size(); i++) {
            string filename = g.models[i].file;

            if (vboMap.find(filename) == vboMap.end()) {
                vector<Point> points;
                load_from_file(models_location + filename, points);
                createVBO(filename, points);
            }
        }
    }

    if (g.subgroups.size() > 0) {
        for (int i = 0; i < g.subgroups.size(); i++) {
            loadGroupModels(g.subgroups[i]);
        }
    }
}

void renderGroup(Group g) {
    glPushMatrix();

    // Apply transformations
    for (Transformation t : g.transf) {
        if (t.type == "translate") {
            glTranslatef(t.t.x, t.t.y, t.t.z);
        }
        else if (t.type == "timed_translation") {
            if (t.t.c.control_points.size() >= 4) {
                float pos[3], deriv[3];
                catmullTime = fmod(catmullTime + 0.001f, 1.0f);
                getGlobalCatmullRomPoint(catmullTime, t.t.c.control_points, pos, deriv);
                glTranslatef(pos[0], pos[1], pos[2]);

                if (drawCatmull) {
                    renderCatmullRomCurve(t.t.c.control_points);
                }
            }
        }
        else if (t.type == "rotate") {
            glRotatef(t.r.angle, t.r.x, t.r.y, t.r.z);
        }
        else if (t.type == "timed_rotation") {
            float angle = fmod(glutGet(GLUT_ELAPSED_TIME) / 1000.0 * 360.0 / t.r.time, 360.0);
            glRotatef(angle, t.r.x, t.r.y, t.r.z);
        }
        else if (t.type == "scale") {
            glScalef(t.s.x, t.s.y, t.s.z);
        }
    }

    // Draw models using VBOs
    for (Model m : g.models) {
        string name = m.file;
        if (vboMap.find(name) != vboMap.end()) {
            drawVBO(vboMap[name], m.r, m.g, m.b);
        }
    }

    // Recursively draw subgroups
    for (Group sub : g.subgroups) {
        renderGroup(sub);
    }

    glPopMatrix();
}

void changeSize(int w, int h) {
    if (h == 0) h = 1;
    float ratio = w * 1.0 / h;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glViewport(0, 0, w, h);
    gluPerspective(45.0f, ratio, 1.0f, 1000.0f);
    glMatrixMode(GL_MODELVIEW);
}

void renderScene(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(cena1.cameras.p.x, cena1.cameras.p.y, cena1.cameras.p.z,
              cena1.cameras.l.x, cena1.cameras.l.y, cena1.cameras.l.z,
              cena1.cameras.up1.x, cena1.cameras.up1.y, cena1.cameras.up1.z);

    // Draw axes
    glBegin(GL_LINES);
    glColor3f(1.0f, 0.0f, 0.0f); // X - red
    glVertex3f(-100.0f, 0.0f, 0.0f);
    glVertex3f(100.0f, 0.0f, 0.0f);

    glColor3f(0.0f, 1.0f, 0.0f); // Y - green
    glVertex3f(0.0f, -100.0f, 0.0f);
    glVertex3f(0.0f, 100.0f, 0.0f);

    glColor3f(0.0f, 0.0f, 1.0f); // Z - blue
    glVertex3f(0.0f, 0.0f, -100.0f);
    glVertex3f(0.0f, 0.0f, 100.0f);
    glEnd();

    glPolygonMode(GL_FRONT_AND_BACK, mode);

    // Apply global transformations
    glTranslatef(posx, posy, posz);
    glRotatef(angle, 0.0, 1.0, 0.0);
    glRotatef(anglex, 1.0, 0.0, 0.0);
    glRotatef(anglez, 0.0, 0.0, 1.0);

    // Enable vertex arrays for VBO rendering
    glEnableClientState(GL_VERTEX_ARRAY);

    // Draw the scene
    renderGroup(cena1.g);

    // Disable vertex arrays
    glDisableClientState(GL_VERTEX_ARRAY);

    glutSwapBuffers();
}

void processKeys(unsigned char c, int xx, int yy) {
    switch (c) {
        case 'a': posx -= 0.1; break;
        case 'd': posx += 0.1; break;
        case 's': posz -= 0.1; break;
        case 'w': posz += 0.1; break;
        case 'r': posy += 0.1; break;
        case 'c': posy -= 0.1; break;
        case 'q': angle -= 15; break;
        case 'e': angle += 15; break;
        case 't': anglex += 15; break;
        case 'v': anglex -= 15; break;
        case 'm': anglez += 15; break;
        case 'n': anglez -= 15; break;
        case 'f': mode = GL_FILL; break;
        case 'l': mode = GL_LINE; break;
        case 'p': mode = GL_POINT; break;
        case 'k': drawCatmull = !drawCatmull; break; // Toggle Catmull-Rom curve display
    }
    glutPostRedisplay();
}

void processSpecialKeys(int key, int xx, int yy) {
    switch (key) {
        case GLUT_KEY_UP: camPos.beta += M_PI / 15; break;
        case GLUT_KEY_DOWN: camPos.beta -= M_PI / 15; break;
        case GLUT_KEY_LEFT: camPos.alpha -= M_PI / 15; break;
        case GLUT_KEY_RIGHT: camPos.alpha += M_PI / 15; break;
    }
    glutPostRedisplay();
}

void initGL() {
    glewInit();
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glEnableClientState(GL_VERTEX_ARRAY);
}

int main(int argc, char **argv) {
    //string path2 = "test_3_1.xml";
    std::string path2 = argv[1];
    string path1 = "../../test_files/" + path2;
    readfile(path1, cena1);

    // Initialize GLUT
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(0, 0);
    glutInitWindowSize(cena1.width, cena1.height);
    glutCreateWindow("Grupo_20@DI-UM");

    initGL();

    // Load models and create VBOs
    loadGroupModels(cena1.g);

    // Set callbacks
    glutDisplayFunc(renderScene);
    glutReshapeFunc(changeSize);
    glutKeyboardFunc(processKeys);
    glutSpecialFunc(processSpecialKeys);
    glutIdleFunc(renderScene); // For animations

    glutMainLoop();

    // Cleanup VBOs
    for (auto& pair : vboMap) {
        glDeleteBuffers(1, &pair.second.vertices);
        if (pair.second.normals) glDeleteBuffers(1, &pair.second.normals);
        if (pair.second.texCoords) glDeleteBuffers(1, &pair.second.texCoords);
    }

    return 0;
}