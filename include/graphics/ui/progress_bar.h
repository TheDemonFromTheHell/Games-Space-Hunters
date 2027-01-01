#pragma once

#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#define mapRange(a1,a2,b1,b2,s) (b1 + (s-a1)*(b2-b1)/(a2-a1))

typedef uint16_t pb_steps_t;

// alpha
typedef struct{
	SDL_Color colour;
	SDL_Rect rect;
	SDL_Texture* texture;

	pb_steps_t max;
	pb_steps_t current;
} ProgressBarAlpha;

void progress_bar_alpha_update(ProgressBarAlpha* bar);

void progress_bar_alpha_init(ProgressBarAlpha* bar, pb_steps_t max, char* texture_file, SDL_Renderer* renderer);

bool progress_bar_alpha_increment(ProgressBarAlpha* bar);

void progress_bar_alpha_draw(SDL_Renderer* renderer, ProgressBarAlpha* bar);

// curtain

typedef struct{
	SDL_Color colour;
	SDL_Rect rect; // unusual use: x - at centre, w - maximum width
	SDL_Rect cutting;
	int texture_w;
	SDL_Texture* texture;

	pb_steps_t max;
	pb_steps_t current;
} ProgressBarCurtain;

void progress_bar_curtain_update(ProgressBarCurtain* bar);

void progress_bar_curtain_init(ProgressBarCurtain* bar, pb_steps_t max, char* texture_file, SDL_Renderer* renderer);

bool progress_bar_curtain_increment(ProgressBarCurtain* bar);

void progress_bar_curtain_draw(SDL_Renderer* renderer, ProgressBarCurtain* bar);
