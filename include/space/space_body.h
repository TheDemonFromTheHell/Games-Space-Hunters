#pragma once

#include "../vector.h"
#include "../types.h"
#include "constants.h"

struct SpaceBody{
	char name[NAME_LENGHT];

	spaceweight_t weight;

	Vector2d coordinates;
	double angle;

	Vector2d forse;
	double angle_speed; // or angle_moment
};
