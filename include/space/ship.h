#pragma once

#include "../vector.h"
#include "constants.h"

struct Ship{
	uint32_t id; // id in the System(rudiment?)
	char name[NAME_LENGTH];

	spaceweight_t weight;

	Vector2d coordinates;
	double angle;

	bool is_on_planet; // this is not good
};
