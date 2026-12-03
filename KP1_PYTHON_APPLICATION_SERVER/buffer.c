#include <stdio.h>

#include "buffer.h"
#include "event.h"

int add_buffer(Event* e, Event* evs, int i) {

	if (i >= SIZE_OF_BUFFER) return BUFFER_ERROR;

	evs[i] = *e;

	return OK;
}

int archive(int count) {

	if (count >= (int)(SIZE_OF_BUFFER * 0.8)) return FULL_OF_BUFFER;
	
	return OK;
}