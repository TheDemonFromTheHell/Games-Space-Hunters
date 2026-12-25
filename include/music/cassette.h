#pragma once

#include <SDL2/SDL_mixer.h>
#include "constants.h"

typedef struct{
	char name[CASSETTE_NAME_LENGTH];
	
	char* file;
	Mix_Music* music;

	
} MusicCassette;


void m_cassette_upload_music(MusicCassette* cassette);
