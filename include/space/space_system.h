#pragma once

#include "star.h"
#include "planet.h"
#include "asteroid_belt.h"
#include "comet.h"

struct SpaceSystem{
	char name[NAME_LENGHT];
	Star star;
};
