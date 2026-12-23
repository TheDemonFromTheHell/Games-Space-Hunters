#pragma once

#include "../types.h"
#include "constants.h"

struct Star{
	char name[NAME_LENGHT];

	spaceradius_t radius;
	spaceweight_t weight;

	spacebright_t brightness;

	double axis_angle;
	double angle_speed;

	double current_angle;
};
