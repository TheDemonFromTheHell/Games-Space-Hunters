#pragma once

#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "../colour.h"

#define mapRange(a1,a2,b1,b2,s) (b1 + (s-a1)*(b2-b1)/(a2-a1))

typedef uint16_t pb_steps_t;

typedef struct{
	Colour colour;
	SDL_Rect rect;
	SDL_Texture* texture;

	pb_steps_t max;
	pb_steps_t current;
} ProgressBar;

void progress_bar_update(ProgressBar* bar);

void progress_bar_init(ProgressBar* bar, pb_steps_t max, char* texture_file, SDL_Renderer* renderer);

bool progress_bar_increment(ProgressBar* bar);

void progress_bar_draw(SDL_Renderer* renderer, ProgressBar* bar);
