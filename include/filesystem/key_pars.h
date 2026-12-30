#pragma once

#include <stdio.h>
#include <string.h>

#define KEY_MAX_LENGTH 256

typedef struct{
	char* key;
	int length;
} Keys;

int key_pars(FILE* file, Keys* keys, int count);
