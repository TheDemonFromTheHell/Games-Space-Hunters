#pragma once

#include <SDL2/SDL.h>
#include <stdbool.h>

typedef struct{
	uint8_t length;
	uint8_t current_frame;
	
	bool direction;
	SDL_Rect current_rect;
} Animation;

bool animation_next(Animation* animation);
