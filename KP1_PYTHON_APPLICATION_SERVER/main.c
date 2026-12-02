#define _CRT_SECURE_NO_WARNINGS
#define FILE_NAME "input.txt"
#include <stdio.h>
#include <locale.h>
#include "event.h"
#include "input.h"

int main(void) {

	setlocale(LC_ALL, "RUS");

	FILE* ptr_file;
	Event e;
	int count_input_lines = 0;
	int count_valid_lines = 0;
	int status;


	if ((ptr_file = fopen(FILE_NAME, "rt")) == NULL) { printf("Ошибка чтения файла\n"); return -1; }

	while ((status =read_line(ptr_file, &e)) != END_OF_FILE) {

		count_input_lines++;
		if (status == OK) count_valid_lines++;
		
	}
	
	fclose(ptr_file);

	printf("Всего строк: %d\n", count_input_lines);
	printf("Корректных строк: %d\n", count_valid_lines);



	return 0;
}