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
	Event e;

	Event evs[SIZE_OF_BUFFER];
	int count_input_lines = 0;
	int count_valid_lines = 0;
	int count_lines_in_buffer = 0;
	int status_of_input_line;
	int total_in_archive = 0;
	int total_duplicate = 0;


	if ((ptr_file = fopen(FILE_NAME, "rt")) == NULL) { printf("Ошибка чтения файла\n"); return -1; }

	while ((status_of_input_line = read_line(ptr_file, &e)) != END_OF_FILE) {

		count_input_lines++;

		if (status_of_input_line == OK) {
			count_valid_lines++;

			if (add_buffer(&e, evs, count_lines_in_buffer) == BUFFER_ERROR) { printf("Ошибка: Переполнение буфера\n"); break; }
			count_lines_in_buffer++;

			if (archive(count_lines_in_buffer) == FULL_OF_BUFFER) { 
				
				total_in_archive += buffer_arch(evs, count_lines_in_buffer, &total_duplicate);

				count_lines_in_buffer = 0;
			}
		}
	}

	if (count_lines_in_buffer != 0) total_in_archive += buffer_arch(evs, count_lines_in_buffer, &total_duplicate);
	
	fclose(ptr_file);

	printf("\nВсего строк: %d\n", count_input_lines);
	printf("Корректных строк: %d\n", count_valid_lines);
	printf("Всего заархивировано строк: %d\n", total_in_archive);
	printf("Отброшено дубликатов: %d\n", total_duplicate);

	return 0;
}