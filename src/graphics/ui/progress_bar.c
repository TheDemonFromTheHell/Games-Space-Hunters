#include "graphics/ui/progress_bar.h"

void progress_bar_update(ProgressBar* bar){
	uint8_t alpha = mapRange(0,bar->max,0,255,bar->current);
	SDL_SetTextureAlphaMod(bar->texture, alpha);
}

void progress_bar_init(ProgressBar* bar, pb_steps_t max, char* texture_file, SDL_Renderer* renderer){
	if(bar != NULL){
		bar->max = max; bar->current = 0;

		SDL_Surface* surface = IMG_Load(texture_file);
		if(surface != NULL){
			bar->texture =
				SDL_CreateTextureFromSurface(renderer, surface);
			if(bar->texture != NULL) free(surface);
			SDL_SetTextureColorMod(bar->texture,
				bar->colour.r, bar->colour.g, bar->colour.b
			);
		} else bar->texture = NULL;

		progress_bar_update(bar);
	} return;
}

bool progress_bar_increment(ProgressBar* bar){
	bar->current++;

	progress_bar_update(bar);
	if(bar->current == bar->max){
		return true;
	} else if(bar->current > bar->max){
		bar->current = 0;
		progress_bar_update(bar);
	} return false;
}

void progress_bar_draw(SDL_Renderer* renderer, ProgressBar* bar){
	SDL_RenderCopy(renderer, bar->texture, NULL, &bar->rect);
}
