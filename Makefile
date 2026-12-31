all:
	gcc src/main.c -o build/main $$(pkg-config --cflags --libs sdl2 SDL2_image SDL2_ttf SDL2_mixer) -std=c2x -pedantic -Wall -Iinclude src/space/orbit.c src/space/planet.c src/vector.c src/graphics/orbit_accelerator.c src/graphics/ui/progress_bar.c -lm # -fsanitize=address -g

run:
	make all
	./build/main
