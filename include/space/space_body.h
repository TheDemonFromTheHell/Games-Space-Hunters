#pragma once

#include "../vector.h"
#include "../types.h"
#include "constants.h"

typedef struct{
	char name[NAME_LENGHT];

	spaceweight_t weight;

	Vector2d coordinates;
	double angle;

	Vector2d force;
	double angle_speed; // or angle_moment
} SpaceBody;
