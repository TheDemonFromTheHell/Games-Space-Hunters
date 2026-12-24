#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <stdio.h>

int main(){
	if(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_MUSIC)){
		printf("Graphics or music init error\n");
		return 1;
	}
	
	SDL_Window* window = SDL_CreateWindow(
		"Space-Huters",
		SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED,
		WINDOW_WIDTH,
		WINDOW_HEIGHT,
		SDL_WINDOW_SHOWN
	);

	if(window == NULL){
		printf("Window create error\n");
		SDL_Quit();
		return 1;
	}

	SDL_renderer* renderer = SDL_CreateRenderer(
			window,
			-1,
			SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
		);
	if(renderer == NULL){
		printf("Renderer create error\n");
		SDL_DestroyWindow(window);
		SDL_Quit();
		return 1;
	}

	SDL_Event event;



	return 0;
}
