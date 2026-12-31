#pragma once

#include "filesystem/resource.h"

void resource_create_root(Resource** pointer, tinydir_file value){
	if(pointer != NULL){
		Resource* root = (Resource*)malloc(sizeof(Resource));
		root->file = value;
		root->next = NULL;
		*pointer = root;
	} return;
}

void resource_add(Resource* pointer, tinydir_file value){
	if(pointer != NULL){
		Resource* last = pointer;
		while(last->next != NULL) last = last->next;

		last->next = (Resource*)malloc(sizeof(Resource));
		last->next->file_name = value;
		last->next->next = NULL;
	} return;
}

void resource_delete_root(Resource** pointer){
	if(*pointer != NULL){
		if((*pointer)->next != NULL){
			Resource* first = (*pointer)->next;
			free(*pointer); *pointer = first;
		} else
		free(*pointer); *pointer = NULL;
	} return;
}

void resource_delete_last(Resource* pointer){
	if(pointer != NULL){
		if(pointer->next == NULL) Resource_delete_root(pointer);
		else{
		Resource* prelast = pointer;
			while(prelast->next->next != NULL){
				Reourse* last = prelast->next;
				prelast->next = prelast->next->next;
				prelast = last;
			}

			free(prelast->next); prelast->next = NULL;
		}
	} return;
}

void resource_delete_all(Resource* pointer){
	Resource* past;
	while(pointer != NULL){
		past = pointer;
		pointer = past->next;

		free(past);
	} return;
}
