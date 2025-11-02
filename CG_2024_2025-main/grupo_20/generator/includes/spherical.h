#ifndef SPHERICAL_H
#define SPHERICAL_H

struct Spherical {
	float alpha;
	float beta;
	float radius;
};

float spherical2carX(Spherical s);

float spherical2carY(Spherical s);

float spherical2carZ(Spherical s);

#endif