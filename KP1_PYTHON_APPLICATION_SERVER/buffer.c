#include <stdio.h>
#include <stdlib.h>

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

int del_duplicate(Event* evs, int size) {

	int new_size = size;

	for (int i = 0; i < new_size - 1; i++) {

		for (int j = i + 1; j < new_size; j++) {

			if ((evs[i].node == evs[j].node) && (evs[i].requests == evs[j].requests) && abs((((evs[j].h * 60 + evs[j].m) - (evs[i].h * 60 + evs[i].m)))) <= 10) {

				new_size--;

				for (int k = j; k < new_size; k++) {

					evs[k] = evs[k + 1];
				}

				j--;
			}

		}
	}

	return new_size;
}

Event* find_event(Event* evs, Event* max_req_event, int size) {

	int maximum = evs[0].requests;
	*max_req_event = evs[0];

	for (int i = 1; i < size; i++) {

		if (evs[i].requests > maximum) { maximum = evs[i].requests;  *max_req_event = evs[i]; }
	}

	return max_req_event;
}

Event* sort_events(Event* evs, int size) {

	for (int i = 0; i < size - 1; i++) {

		int min = evs[i].h * 60 + evs[i].m;

		for (int k = i + 1; k < size; k++) {

			if ((evs[k].h * 60 + evs[k].m) <= min) {

				min = evs[k].h * 60 + evs[k].m;
				Event temp = evs[k];
				evs[k] = evs[i];
				evs[i] = temp;
			}
		}
	}

	return evs;
}

int buffer_arch(Event* evs, int count, int* duplicates) {
	
	Event max_req_event;

	int new_count = del_duplicate(evs, count);

	*duplicates += count - new_count;

	find_event(evs, &max_req_event, new_count);

	printf("Событие с максимальным количеством requests: {%.2d:%.2d %d %d %d}\n", max_req_event.h, max_req_event.m, max_req_event.node, max_req_event.requests, max_req_event.errors);

	sort_events(evs, new_count);

	printf("Архивация %d событий\n", new_count); 
		
	return new_count;
}