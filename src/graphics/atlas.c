#include "graphics/atlas.h"

AtlasType atlas_type_pars(Resource* resource){
	if(resource->file.name[5] == 'S') return ATLAS_SINGLES;
	else if(resource->file.name[5] == 'A') return ATLAS_ANIMATIONS;
	else return ATLAS_ERRORTYPE;
}

void atlas_size_pars(Resource* atlas, int* h, int* w){
	int i = 6; *h = 0; *w = 0; int period = 0;
	while(atlas->file.name[i] != 'x'){
		*w += (atlas->file.name[i] - '0') * pow(10, period);
		i++; period++;
	} i++; period = 0;
	
	while(atlas->file.name[i] != '_'){
		*h += (atlas->file.name[i] - '0') * pow(10, period);
		i++; period++;
	}
}

AtlasSingle atlas_single_pars(Resource* atlas, Resource* cutting, SDL_Renderer* renderer){
	int h, w; atlas_size_pars(atlas, &h, &w);
	AtlasSingle result;

	SDL_Surface* surface = IMG_Load(atlas->file.path);

	if(surface == NULL){
		result.texture = NULL;
		return result;
	}

	result.texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_DestroySurface(surface);

	if(texture == NULL){
		result.sprites = NULL; return result;
	}

	FILE* cut = fopen(cutting->file.path, "r");
	Keys* keys = malloc(ATLAS_SINGLE_MAX_SIZE * sizeof(Keys));
	int count = key_pars(cut, keys, ATLAS_SINGLE_MAX_SIZE);

	rewind(cut);
	char error_buffer[128];
	toml_table_t* t_c =
		toml_parse_file(cut, error_buffer, sizeof(error_buffer));
	if(!t_c){
		result.sprites = NULL;
		return result;
	}

	result.sprites = malloc(count * sizeof(Sprite));
	result.count = count;

	for(int i = 0; i < count; i++){
		toml_table_t* current_key_table =
			toml_table_in(t_c, keys[i]->key);
		toml_datum_t value = toml_int_in(current_key_table, "row");
		if(value.ok){
			result.sprites[i].y = value.u.i * h;
		} value = toml_int_in(current_key_table, "collumn");
		if(value.ok){
			result.sprites[i].x = value.u.i * w;
		}

		result.sprites[i].h = h; result.sprites[i].w = w;
	} free(t_c);

	return result;
}

AtlasAnimation atlas_animation_pars(Resource* atlas, Resource* cutting, SDL_Renderer* renderer){
	int h, w; atlas_size_pars(atlas, &h, &w);
	AtlasAnimation result;

	SDL_Surface* surface = IMG_Load(atlas->file.path);

	if(surface == NULL){
		result.texture = NULL;
		return result;
	}

	result.texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_DestroySurface(surface);

	if(texture == NULL){
		result.animations = NULL; return result;
	}

	FILE* cut = fopen(cutting->file.path, "r");
	Keys* keys = malloc(ATLAS_ANIMATION_MAX_SIZE * sizeof(Keys));
	int count = key_pars(cut, keys, ATLAS_ANIMATION_MAX_SIZE);

	rewind(cut);
	char error_buffer[128];
	toml_table_t* t_c =
		toml_parse_file(cut, error_buffer, sizeof(error_buffer));
	if(!t_c){
		result.animations = NULL;
		return result;
	}

	result.animations = malloc(count * sizeof(Animation));
	result.count = count;

	for(int i = 0; i < count; i++){
		toml_table_t* current_key_table =
			toml_table_in(t_c, keys[i]->key);
		toml_datum_t value = toml_int_in(current_key_table, "row");
		if(value.ok){
			result.animations[i].current_rect.y =
				value.u.i * h;
		} value = toml_int_in(current_key_table, "collumn");
		if(value.ok){
			result.animations[i].current_rect.x =
				value.u.i * w;
		} value = toml_int_in(current_key_table, "length");
		if(value.ok){
			result.animations[i].length = value.u.i;
		}
		result.animations[i].current_rect.h = h;
		result.animations[i].current_rect.w = w;

		result.animations[i].current_frame = 0;
	} free(t_c);

	return result;
}
