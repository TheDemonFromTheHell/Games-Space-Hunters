#include "filesystem/key_pars.h"

int key_pars(FILE* file, Keys* keys, int count){
	int i = 0; char buffer[KEY_MAX_LENGTH];
	while((fgets(buffer, KEY_MAX_LENGTH, file) != NULL) && i < count){
		if(buffer[0] == '['){
			keys[i]->length = strlen(buffer) - 3; // the '[' and "]\n"
			buffer[strcspn(buffer, "]")] = '\0';
			keys[i]->key = malloc(keys[i]->length);
			for(int j = 0; j < keys[i]->length; j++){
				keys[i]->key[j] = buffer[j + 1];
			} i++;
		}
	} return i;
}
