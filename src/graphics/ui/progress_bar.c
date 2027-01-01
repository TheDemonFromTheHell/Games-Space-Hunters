#include "graphics/ui/progress_bar.h"

void progress_bar_alpha_update(ProgressBarAlpha* bar){
	uint8_t alpha = mapRange(0,bar->max,0,255,bar->current);
	SDL_SetTextureAlphaMod(bar->texture, alpha);
}

void progress_bar_alpha_init(ProgressBarAlpha* bar, pb_steps_t max, char* texture_file, SDL_Renderer* renderer){
	if(bar != NULL){
		bar->max = max; bar->current = 0;

		SDL_Surface* surface = IMG_Load(texture_file);
		if(surface != NULL){
			bar->texture =
				SDL_CreateTextureFromSurface(renderer, surface);
			free(surface);
			SDL_SetTextureColorMod(bar->texture,
				bar->colour.r, bar->colour.g, bar->colour.b
			);
		} else bar->texture = NULL;

		progress_bar_alpha_update(bar);
	} return;
}

bool progress_bar_alpha_increment(ProgressBarAlpha* bar){
	bar->current++;

	bool overflow = false;
	if(bar->current == bar->max){
		overflow = true;
	} else if(bar->current > bar->max)
		bar->current = 0;

	progress_bar_alpha_update(bar);

	return overflow;
}

void progress_bar_alpha_draw(SDL_Renderer* renderer, ProgressBarAlpha* bar){
	SDL_RenderCopy(renderer, bar->texture, NULL, &bar->rect);
}

// curtain
void progress_bar_curtain_update(ProgressBarCurtain* bar){
	bar->cutting.w = mapRange(0,bar->max,0,bar->texture_w,bar->current);
	bar->cutting.x = (bar->texture_w - bar->cutting.w) / 2;
}

void progress_bar_curtain_init(ProgressBarCurtain* bar, pb_steps_t max, char* texture_file, SDL_Renderer* renderer){
	bar->max = max; bar->current = 0;
	bar->cutting.y = 0;

	SDL_Surface* surface = IMG_Load(texture_file);
	if(surface != NULL){
		bar->texture =
			SDL_CreateTextureFromSurface(renderer, surface);
		free(surface);
		SDL_SetTextureColorMod(bar->texture,
			bar->colour.r, bar->colour.g, bar->colour.b
		);
	} else bar->texture = NULL;

	SDL_QueryTexture(
		bar->texture, NULL, NULL, &bar->texture_w, &bar->cutting.h
	);

	progress_bar_curtain_update(bar);
}

bool progress_bar_curtain_increment(ProgressBarCurtain* bar){
	bar->current++;

	bool overflow = false;
	if(bar->current == bar->max){
		overflow = true;
	} else if(bar->current > bar->max)
		bar->current = 0;

	progress_bar_curtain_update(bar);

	return overflow;
}

void progress_bar_curtain_draw(SDL_Renderer* renderer, ProgressBarCurtain* bar){
	SDL_Rect dstrect = (SDL_Rect){
		mapRange((bar->texture_w / 2),0,bar->rect.x,(bar->rect.x - bar->rect.w / 2),bar->cutting.x),
		bar->rect.y,
		mapRange(0,bar->texture_w,0,bar->rect.w,bar->cutting.w),
		bar->rect.h
	};

	SDL_RenderCopy(renderer, bar->texture, &bar->cutting, &dstrect);
}
