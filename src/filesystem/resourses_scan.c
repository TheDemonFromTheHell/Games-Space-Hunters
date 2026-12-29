#pragma once

#include "filesystem/resourse_scan.h"

void resourse_add(Resourse* pointer, tinydir_file value){
	if(pointer == NULL){
		pointer = (Resourse*)malloc(sizeof(Resourse));
		pointer->file_name = value;
		pointer->next = NULL;
	} else{
		Resourse* last = pointer;
		while(last->next != NULL) last = last->next;
		
		last->next = (Resourse*)malloc(sizeof(Resourse));
		last->next->file_name = value;
		last->next->next = NULL;
	}
}

void resourse_delete_root(Resourse* pointer){
	if(pointer != NULL){
		if(pointer->next != NULL){
			Resourse* first = pointer->next;
			free(pointer); pointer = first;
		} else
		free(pointer); pointer = NULL;
	} return;
}

void resourse_delete_last(Resourse* pointer){
	if(pointer != NULL){
		if(pointer->next == NULL) resourse_delete_root(pointer);
		else{
		Resourse* prelast = pointer;
			while(prelast->next->next != NULL){
				Reourse* last = prelast->next;
				prelast->next = prelast->next->next;
				prelast = last;
			}
			
			free(prelast->next); prelast->next = NULL;
		}
	} return;
}

void resourse_delete_all(Resourse* pointer){
	if(pointer != NULL){
		while(pointer.next != NULL){
			Resourse* last = pointer->next;
			while(last->next != NULL) last = last->next;
			free(last); // without last = NULL; because before will be freed too
		}
			free(pointer); pointer = NULL;
	} return;
}

Scan scan_search(char* search_path){
	Scan scan; scan.search_path = search_path;
	scan.founded = NULL;
	tinydir_dir dir;
	tinydir_open(&dir, search_path);

	while (dir.has_next){
		tinydir_file file;
		tinydir_readfile(&dir, &file);

		
		if (!file.is_dir){
			resourse_add(scan.founded, file);
		}

		tinydir_next(&dir);
	}

	tinydir_close(&dir);
	return scan;
}
