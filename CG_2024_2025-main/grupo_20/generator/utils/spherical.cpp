#define _USE_MATH_DEFINES
#include <math.h>

#include "../includes/spherical.h"

float spherical2carX(Spherical s) {
	return s.radius * cos(s.beta) * sin(s.alpha);
}

float spherical2carY(Spherical s) {
	return s.radius * sin(s.beta);
}

float spherical2carZ(Spherical s) {
	return s.radius * cos(s.beta) * cos(s.alpha);
}