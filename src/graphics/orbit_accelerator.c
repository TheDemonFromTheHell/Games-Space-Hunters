#include "graphics/orbit_accelerator.h"

void orbit_accelerator_construct(OrbitAccelerator* accelerator, Orbit* orbit, double step, int scale){
	accelerator->orbit = orbit;
	accelerator->count = (2 * M_PI) / step;
	accelerator->scale = scale;
	accelerator->points =
		malloc(accelerator->count * sizeof(SDL_Point));
}

void orbit_accelerator_update(OrbitAccelerator* accelerator){
	double step = (2 * M_PI) / accelerator->count;
	for(int i = 0; i < accelerator->count; i++){
		accelerator->points[i].x =
			accelerator->scale *
			orbit_form_x(accelerator->orbit, i * step);
		accelerator->points[i].y =
			accelerator->scale *
			orbit_form_y(accelerator->orbit, i * step);
	}
}

void orbit_accelerator_draw(SDL_Renderer* renderer, OrbitAccelerator* accelerator){
	SDL_RenderDrawPoints(renderer, accelerator->points, accelerator->count);
}
