#pragma once

#include "../land/world.h"
#include "orbit.h"

typedef struct{
	Orbit orbit; double true_anomaly; double epohe;
	double angle_speed;
	
	spaceradius_t radius;
	SpaceBody body;

	World world;
} Planet;

void planet_true_anomaly_update(Planet* planet);

void planet_coordinations_update(Planet* planet, time_t t);

void planet_coordinations_angle_update(Planet* planet);
