#pragma once

#include "resource.h"

typedef struct{
	char* search_path;
	Resource* founded;
} Scan;


Scan scan_search(char* search_path);
