#ifndef BUFFER_H
#define BUFFER_H

#include "event.h"

#define SIZE_OF_BUFFER 10
#define FULL_OF_BUFFER -7
#define BUFFER_ERROR -8

int add_buffer(Event* e, Event* evs, int i);
int archive(int count);
int del_duplicate(Event* evs, Event* archive, int size);
Event* find_event(Event* evs, Event* max_req_event, int size);
Event* sort_events(Event* evs, int size);
int buffer_process(Event* evs, Event* archive, int count, int* duplicates);

#endif