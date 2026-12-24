#include "music/cassette.h"

void m_cassette_upload_music(MusicCassette* cassette){
	cassette->music = Mix_LoadMUS(cassette->file);
}
