#ifndef INPUT_H
#define INPUT_H

#define MAX_LINE 100
#define END_OF_FILE 0

#include <stdio.h>
#include "event.h"

int read_line(FILE* file, Event* events);

#endif 