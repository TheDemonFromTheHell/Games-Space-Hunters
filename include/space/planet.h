#pragma once

#include "../land/world.h"
#include "orbit.h"
#include "../vector.h"

struct Planet{
	char name[NAME_LENGTH];
	Orbit orbit; double true_anomaly; double epohe;
	double angle_speed;
	
	spaceraduis_t radius;
	spaceweight_t weight;
	
	bool direction;
	double angle;

	double angle_speed;

	Vector2d coordinations;

	World world;
};

void planet_true_anomaly_update(Planet* planet, spaceweight_t star_m);

void planet_coordinations_update(Planet* planet, time_t t);
