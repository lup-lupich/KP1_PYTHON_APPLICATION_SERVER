#include <stdio.h>

#include "event.h"

void write_to_file(FILE* ptr_file, Event* evs, int size) {
	
	for (int i = 0; i < size; i++) {

		fprintf(ptr_file, "%02d:%02d %d %d %d\n", 
				evs[i].h, evs[i].m, evs[i].node, evs[i].requests, evs[i].errors);
	}

}