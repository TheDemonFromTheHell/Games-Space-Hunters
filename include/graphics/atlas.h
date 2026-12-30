#pragma once

#include <stdlib.h>
#include <math.h>
#include <SDL2/SDL_image.h>
#include "sprite.h"
#include "animation.h"
#include "../filesystem/resource.h"
#include "../filesystem/key_pars.h"
#include "../toml-c.h"

#define ATLAS_SINGLE_MAX_SIZE 1024
#define ATLAS_ANIMATION_MAX_SIZE 32

typedef enum{
	ATLAS_SINGLES = 0, ATLAS_ANIMATIONS = 1, ATLAS_ERRORTYPE = 2
} AtlasType;

typedef struct{
	SDL_Texture* texture;
	Sprite* sprites;
	int count;
} AtlasSingle;

typedef struct{
	SDL_Texture* texture;
	Animation* animations;
	int count;
} AtlasAnimation

AtlasType atlas_type_pars(Resource* resource);

void atlas_size_pars(Resource* resource, int* h, int* w);

AtlasSingle atlas_single_pars(Resource* atlas, Resource* cutting, SDL_Renderer* renderer);

AtlasAnimation atlas_animation_pars(Resource* atlas, Resource* cutting, SDL_Renderer* renderer);
