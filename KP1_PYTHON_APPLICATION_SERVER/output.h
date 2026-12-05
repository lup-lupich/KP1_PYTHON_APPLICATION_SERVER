#ifndef OUTPUT_H
#define OUTPUT_H

#include <stdio.h>
#include "event.h"

void write_to_file(FILE* ptr_file, Event* evs, int size);

#endif