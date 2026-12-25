#pragma once

#include "space_body.h"
#include "../graphics/colour.h"

typedef struct{
	uint32_t id; // id in the System(rudiment?)
	SpaceBody body;
	
	Colour colour;
} SpaceShip;
