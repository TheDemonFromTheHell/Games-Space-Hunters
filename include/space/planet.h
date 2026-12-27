#pragma once

#include "../land/world.h"
#include "orbit.h"

typedef struct{
	Orbit orbit; double true_anomaly; double epohe;
	double angle_speed;
	
	spaceraduis_t radius;
	spaceweight_t weight;
	
	SpaceBody body;

	World world;
} Planet;

void planet_true_anomaly_update(Planet* planet);

// this for map!!! don't forget mul this to large_halfaxis for space!!!
void planet_coordinations_update(Planet* planet, time_t t);
