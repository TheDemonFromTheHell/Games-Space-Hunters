#pragma once

#include <SDL2/SDL_ttf.h>

typedef struct{
	char* text;
	SDL_Color colour;
	TTF_Font* font;

	SDL_Texture* texture;

	SDL_Rect rect; // do not resize: call text_update
} Text;

void text_update(Text* text, SDL_Renderer* renderer);

void text_draw(SDL_Renderer* renderer, Text* text);
