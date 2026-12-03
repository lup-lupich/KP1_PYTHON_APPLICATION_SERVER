#define _CRT_SECURE_NO_WARNINGS
#define FILE_NAME "input.txt"
#include <stdio.h>
#include <locale.h>
#include "event.h"
#include "input.h"
#include "buffer.h"

int main(void) {

	setlocale(LC_ALL, "RUS");

	FILE* ptr_file;
	Event e, max_req_event;

	Event evs[SIZE_OF_BUFFER];
	int count_input_lines = 0;
	int count_valid_lines = 0;
	int count_lines_in_buffer = 0;
	int status_of_input_line;
	int total_in_archive = 0;


	if ((ptr_file = fopen(FILE_NAME, "rt")) == NULL) { printf("Ошибка чтения файла\n"); return -1; }

	while ((status_of_input_line = read_line(ptr_file, &e)) != END_OF_FILE) {

		count_input_lines++;

		if (status_of_input_line == OK) {
			count_valid_lines++;

			if (add_buffer(&e, evs, count_lines_in_buffer) == BUFFER_ERROR) { printf("Ошибка: Переполнение буффера\n"); break; }
			count_lines_in_buffer++;

			if (archive(count_lines_in_buffer) == FULL_OF_BUFFER) { 
				
				count_lines_in_buffer = del_duplicate(evs, count_lines_in_buffer);

				find_event(evs, &max_req_event, count_lines_in_buffer);

				printf("Событие с макимальным количество requests: {%d:%d %d %d %d}\n", max_req_event.h, max_req_event.m, max_req_event.node, max_req_event.requests, max_req_event.errors);

				sort_events(evs, count_lines_in_buffer);

				for (int i = 0; i < count_lines_in_buffer; i++) printf("%.2d:%.2d %d %d %d\n", evs[i].h, evs[i].m, evs[i].node, evs[i].requests, evs[i].errors);
				
				total_in_archive += count_lines_in_buffer;

				printf("Архивация %d событий\n", count_lines_in_buffer); count_lines_in_buffer = 0; }
		}
	}
	
	fclose(ptr_file);

	printf("\nВсего строк: %d\n", count_input_lines);
	printf("Корректных строк: %d\n", count_valid_lines);
	printf("Всего заархивировано строк: %d\n", total_in_archive);

	return 0;
}