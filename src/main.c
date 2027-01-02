#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include "space/planet.h"
#include "graphics/orbit_accelerator.h"
#include "graphics/ui/progress_bar.h"

#define CLOCK_C (CLOCKS_PER_SEC / 1000)

int main(){
	Vector2d c = {500, 300};
	SpaceBody body;
	body.weight = 1000000;
	body.coordinates = c;
	body.angle = 0;
	body.name = "STAR";

	SpaceBody planet_body; planet_body.weight = 50;
	planet_body.name = "THE_BEST";

	Planet planet; planet.body = planet_body;
	planet.true_anomaly = 0;

	planet.orbit.direction = true;
	
	planet.orbit.perigee_argument = 0;
	planet.orbit.large_halfaxis = 200;
	planet.orbit.excentrisity = 0.75;
	planet.orbit.centrebody = &body;
	
	orbit_constants_calc(&planet.orbit, planet.body.weight);

	OrbitAccelerator orbitA;
	orbit_accelerator_construct(
		&orbitA, &planet.orbit, (2 * M_PI) / ORBIT_STEP, 1
	);

	planet_coordinations_angle_update(&planet);

	if(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)){
		printf("Graphics or audio init error\n");
		return 1;
	}

	IMG_Init(IMG_INIT_PNG);

	TTF_Init();

	int WINDOW_WIDTH = 1920;
	int WINDOW_HEIGHT = 1080;

	SDL_Window* window = SDL_CreateWindow(
		"Space-Huters",
		SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED,
		WINDOW_WIDTH,
		WINDOW_HEIGHT,
		SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN
	);

	if(window == NULL){
		printf("Window create error\n");
		SDL_Quit();
		return 1;
	} SDL_GetWindowSize(window, &WINDOW_WIDTH, &WINDOW_HEIGHT);

	body.coordinates.x = WINDOW_WIDTH / 2;
	body.coordinates.y = WINDOW_HEIGHT / 2;

	orbit_accelerator_update(&orbitA);
	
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

	SDL_Texture* intro;
	SDL_Surface* surface = IMG_Load("resources/atlases/intro.png");
	if(surface != NULL){
		intro = SDL_CreateTextureFromSurface(renderer, surface);
		free(surface);
	} else return -1;

	ProgressBarCurtain bar; bar.colour = (SDL_Color){0x77, 0x11, 0, 0xFF};
	bar.rect = (SDL_Rect){WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 + 200, 1024, 32};
	progress_bar_curtain_init(&bar, 600, "resources/atlases/progress_bar4.png", renderer);
	if(bar.texture == NULL) return -1;
	SDL_Event event;


	TTF_Font* font = TTF_OpenFont("resources/font/Hooskai-Chamfered-Square-Regular.ttf", 42);
	if(font == NULL) return -1;
	SDL_Surface* text_s = TTF_RenderText_Blended(font, "Space-Hunters", bar.colour);
	if(text_s == NULL) return -1;
	SDL_Rect text_rect = (SDL_Rect){0, 0, text_s->w, text_s->h};

	SDL_Texture* text = SDL_CreateTextureFromSurface(renderer, text_s);
	if(text == NULL) return -1;

	free(text_s);

	bool run = true;

	SDL_Rect star_rect = (struct SDL_Rect){
		body.coordinates.x - 25 / 2, body.coordinates.y - 25 / 2,
		25, 25
	};

	SDL_Rect planet_rect = (struct SDL_Rect){
		0, 0,
		20, 20
	};
	clock_t t = clock();
	while(run){
		while(SDL_PollEvent(&event)){
			if(event.type == SDL_QUIT) run = false;
		}
		
		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
		SDL_RenderClear(renderer);

		//SDL_RenderCopy(renderer, intro, NULL, NULL);

		SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);

		orbit_accelerator_draw(renderer, &orbitA);

		SDL_SetRenderDrawColor(renderer, 0x58, 0x2C, 0x0E, 0xFF);

		SDL_RenderFillRect(renderer, &star_rect);
		
		SDL_SetRenderDrawColor(renderer, 25, 25, 128, 255);
		
		if(t / CLOCK_C != clock() / CLOCK_C){
			planet_coordinations_angle_update(&planet);
			planet_true_anomaly_update(&planet);
			progress_bar_curtain_increment(&bar);
			t = clock();
		}
		SDL_RenderCopy(renderer, text, NULL, &text_rect);
		planet_rect.x = planet.body.coordinates.x - 10;
		planet_rect.y = planet.body.coordinates.y - 10;

		SDL_RenderFillRect(renderer, &planet_rect);

		progress_bar_curtain_draw(renderer, &bar);

		SDL_RenderPresent(renderer);
		
		//printf("%li", t);
		//printf("\n");
	}
	SDL_DestroyTexture(text);
	free(orbitA.points);
	SDL_DestroyTexture(bar.texture);
	TTF_CloseFont(font);
	TTF_Quit();
	IMG_Quit();
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}
