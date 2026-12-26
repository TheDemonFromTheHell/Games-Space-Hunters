#pragma once

#include "../vector.h"
#include "../types.h"

typedef struct{
	char* name;

	spaceweight_t weight;

	Vector2d coordinates;
	double angle;

	Vector2d force;
	double angle_speed; // or angle_moment
} SpaceBody;
