#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <stdio.h>
#include <stdbool.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

int main(){
	if(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)){
		printf("Graphics or audio init error\n");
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

	SDL_Renderer* renderer = SDL_CreateRenderer(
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

	bool run = true;

	while(run){
		while(SDL_PollEvent(&event)){
			if(event.type == SDL_QUIT) run = false;
		}

		SDL_RenderClear(renderer);
		SDL_RenderPresent(renderer);
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}
