#pragma once

#include "tinydir.h"

typedef struct{
	tinydir_file file;
	Resourse* next;
} Resourse;

void resourse_add(Resourse* pointer, tinydir_file value);

void resourse_delete_root(Resourse* pointer);

void resourse_delete_last(Resourse* pointer);

void resourse_delete_all(Resourse* pointer);

typedef struct{
	char* search_path;
	Resourse* founded;
} Scan;


Scan scan_search(char* search_path);
