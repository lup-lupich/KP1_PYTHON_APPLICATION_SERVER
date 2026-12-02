#include <stdio.h>

#include "input.h"
#include "event.h"

int read_line(FILE* file, Event* events) {

	char line[MAX_LINE];
	
	if (fgets(line, MAX_LINE, file) == NULL) return END_OF_FILE;

	return parse_line(line, events);
	
}