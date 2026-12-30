#pragma once

#include "tinydir.h"

typedef struct{
	tinydir_file file;
	Resource* next;
} Resource;

void resource_create_root(Resource** pointer, tinydir_file value);

void resource_add(Resource* pointer, tinydir_file value);

void resource_delete_root(Resource* pointer);

void resource_delete_last(Resource* pointer);

void resource_delete_all(Resource* pointer);
