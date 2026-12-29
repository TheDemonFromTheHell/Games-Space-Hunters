#pragma once

#include "../space/orbit.h"
#include <SDL2/SDL.h>

typedef struct{
	Orbit* orbit;
	SDL_Point* points;
	int count;
	int scale;
} OrbitAccelerator;

void orbit_accelerator_construct(OrbitAccelerator* accelerator, Orbit* orbit, double step, int scale);

void orbit_accelerator_update(OrbitAccelerator* accelerator);

void orbit_accelerator_draw(SDL_Renderer* renderer, OrbitAccelerator* accelerator);
