#pragma once

#include "atmosphere.h"
#include "terrain.h"
//#include "bilding.h"
//#include "character.h"

typedef struct{
	Atmosphere atmosphere;
	Terrain terrain;
//	Bilding* bildings;
} World;
