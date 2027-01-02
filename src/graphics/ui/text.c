#include "graphics/ui/text.h"

void text_update(Text* text, SDL_Renderer* renderer){
	SDL_Surface* surface =
		TTF_RenderText_Blended(text->font, text->text, text->colour);
	if(surface != NULL){
		SDL_DestroyTexture(text->texture);
		text->texture = SDL_CreateTextureFromSurface(renderer, surface);

		text->rect.w = surface->w, text->rect.h = surface->h;

		free(surface);
	}
}

void text_draw(SDL_Renderer* renderer, Text* text){
	SDL_RenderCopy(renderer, text->texture, NULL, &text->rect);
}
