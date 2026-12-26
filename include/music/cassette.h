#pragma once

#include <SDL2/SDL_mixer.h>
#include "constants.h"

typedef struct{
	char* name;
	
	char* file;
	Mix_Music* music;

	
} MusicCassette;


void m_cassette_upload_music(MusicCassette* cassette);
