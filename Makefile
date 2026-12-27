all:
	gcc src/main.c -o build/main $$(pkg-config --cflags --libs sdl2 SDL2_mixer) -std=c2x -pedantic -Wall -Iinclude src/space/orbit.c -lm

run:
	make all
	./build/main
