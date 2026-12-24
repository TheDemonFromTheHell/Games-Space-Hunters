#pragma once

#include "star.h"
#include "planet.h"
#include "asteroid_belt.h"
#include "comet.h"

typedef struct{
	char name[NAME_LENGTH];
	Star star;
} SpaceSystem;
