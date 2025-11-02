#include "points.h"
#include "models.h"

std::vector<Point> boxGenerator(float size, int divisions) {
    Point p;

    std::vector<Point> points;
    
    float step = size / divisions;
    float half = size / 2;

    for (int i = 0; i < divisions; i++) {
        for (int j = 0; j < divisions; j++) {
            // Vértices para cada quadrado na face
            float x0 = -half + i * step;
            float x1 = x0 + step;
            float y0 = -half + j * step;
            float y1 = y0 + step;

            // ---- Desenhar cada face do cubo ----
            // Frente (Z = half)
            p = { x0, y0, half };
            points.push_back(p);

            p = { x1, y0, half };
            points.push_back(p);

            p = { x0, y1, half };
            points.push_back(p);



            p = { x1, y0, half };
            points.push_back(p);

            p = { x1, y1, half };
            points.push_back(p);

            p = { x0, y1, half };
            points.push_back(p);
            
            
            // Trás (Z = -half)
            p = { x0, y0, -half };
            points.push_back(p);

            p = { x0, y1, -half };
            points.push_back(p);

            p = { x1, y0, -half };
            points.push_back(p);



            p = { x1, y0, -half };
            points.push_back(p);

            p = { x0, y1, -half };
            points.push_back(p);

            p = { x1, y1, -half };
            points.push_back(p);

            // Topo (Y = half)
            
            p = { x0, half, y1 };
            points.push_back(p);

            p = { x1, half, y0 };
            points.push_back(p);

            p = { x0, half, y0 };
            points.push_back(p);



            p = { x1, half, y1 };
            points.push_back(p);

            p = { x1, half, y0 };
            points.push_back(p);

            p = { x0, half, y1 };
            points.push_back(p);

            // Base (Y = -half)
            
            p = { x1, -half, y0 };
            points.push_back(p);

            p = { x0, -half, y1 };
            points.push_back(p);

            p = { x0, -half, y0 };
            points.push_back(p);



            p = { x1, -half, y1 };
            points.push_back(p);

            p = { x0, -half, y1 };
            points.push_back(p);

            p = { x1, -half, y0 };
            points.push_back(p);

            // Lateral Direita (X = half)
            
            p = { half, x0, y0 };
            points.push_back(p);

            p = { half, x1, y0 };
            points.push_back(p);

            p = { half, x0, y1 };
            points.push_back(p);



            p = { half, x1, y0 };
            points.push_back(p);

            p = { half, x1, y1 };
            points.push_back(p);

            p = { half, x0, y1 };
            points.push_back(p);

            // Lateral Esquerda (X = -half)
            
            p = { -half, x0, y0 };
            points.push_back(p);

            p = { -half, x0, y1 };
            points.push_back(p);

            p = { -half, x1, y0 };
            points.push_back(p);



            p = { -half, x1, y0 };
            points.push_back(p);

            p = { -half, x0, y1 };
            points.push_back(p);

            p = { -half, x1, y1 };
            points.push_back(p);
        }
    }
    return points;
}