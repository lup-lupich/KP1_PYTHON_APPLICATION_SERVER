#ifndef BUFFER_H
#define BUFFER_H

#include "event.h"

#define SIZE_OF_BUFFER 10
#define FULL_OF_BUFFER -7
#define BUFFER_ERROR -8

int add_buffer(Event* e, Event* evs, int i);
int archive(int count);

#endif