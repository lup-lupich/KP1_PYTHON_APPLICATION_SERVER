#ifndef EVENT_H
#define EVENT_H

#define ERROR_HOUR -1
#define ERROR_MINUTE -2
#define ERROR_NODE -3
#define ERROR_REQUESTS -4
#define ERROR_ERRORS -5
#define ERROR_FORMAT -6
#define OK 1

typedef struct {
	int h;
	int m;
	int node;
	int requests;
	int errors;
} Event;

int check_input_line(Event* events);
int parse_line(const char* line, Event* events);

#endif