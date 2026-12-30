#pragma once

#include "filesystem/scan.h"

Scan scan_search(char* search_path){
	Scan scan; scan.search_path = search_path;
	tinydir_dir dir;
	tinydir_open(&dir, search_path);
	bool first = true;	
	while (dir.has_next){
		tinydir_file file;
		tinydir_readfile(&dir, &file);

		
		if (!file.is_dir){
			if(first){
				resource_create_root(&scan.founded, file);
				first = false;
			} else
				resource_add(scan.founded, file);
		}

		tinydir_next(&dir);
	}

	tinydir_close(&dir);
	return scan;
}
