#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include "event.h"

int check_input_line(Event* events) {

	if (events->h < 0 || events->h > 23) return ERROR_HOUR;
	if (events->m < 0 || events->m > 59) return ERROR_MINUTE;
	if (events->node < 0) return ERROR_NODE;
	if (events->requests < 0) return ERROR_REQUESTS;
	if (events->errors < 0) return ERROR_ERRORS;

	return OK;
}

int parse_line(const char* line, Event* events) {

	int status;
	Event temp;

	if (sscanf(line, "%d:%d %d %d %d", &temp.h, &temp.m, &temp.node, &temp.requests, &temp.errors) != 5) {
		printf("Ошибка: неверный формат строки\n");
		return ERROR_FORMAT;
	}

	status = check_input_line(&temp);

	switch (status) {
		case ERROR_HOUR: printf("Ошибка: неверный час\n"); break;
		case ERROR_MINUTE: printf("Ошибка: неверная минута\n"); break;
		case ERROR_NODE: printf("Ошибка: отрицательный номер узла\n"); break;
		case ERROR_REQUESTS: printf("Ошибка: отрицательное количество запросов\n"); break;
		case ERROR_ERRORS: printf("Ошибка: отрицательное количество ошибок\n"); break;
	}

	if (status == OK) *events = temp;

	return status;
}