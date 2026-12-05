/* Лупачев С.С. бТИИ-262 */

/* Основной модуль программы.
* Осуществляет чтение событий из файла, накопление событий в буфере,
* обработку, архивацию и запись результатов в файл
*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include "event.h"
#include "input.h"
#include "buffer.h"
#include "output.h"
#define FILE_NAME_INPUT "tests/test8.txt"	/* Имя входного файла */
#define FILE_NAME_OUTPUT "output.txt"		/* Имя архивного файла */
#define FILE_ERROR -9						/* Код ошибки открытия файла */

/*
* Запускает чтение, парсинг, накопление в буфере, обработку, архивацию и запись событий в файл
* Возвращает 0 при успешном завершении, FILE_ERROR при ошибке открытия файла
*/
int main(void) {

	setlocale(LC_ALL, "RUS");
	/* Указатели на файлы */
	FILE* ptr_file_in;
	FILE* ptr_file_out;

	/* Структура для считывания событий */
	Event e;

	/* Массивы событий: буфер и архив */
	Event evs[SIZE_OF_BUFFER];
	Event evs_archive[SIZE_OF_BUFFER];

	/* Счетчики */
	int count_input_lines = 0;
	int count_valid_lines = 0;
	int count_lines_in_buffer = 0;
	int total_in_archive = 0;
	int total_duplicate = 0;

	/* Статус проверки строки */
	int status_of_input_line;


	if ((ptr_file_in = fopen(FILE_NAME_INPUT, "rt")) == NULL) { 
		printf("Ошибка чтения файла\n"); 
		return FILE_ERROR;  
	}
	if ((ptr_file_out = fopen(FILE_NAME_OUTPUT, "wt")) == NULL) { 
		printf("Ошибка записи файла\n"); 
		fclose(ptr_file_in);  
		return FILE_ERROR;
	}

	while ((status_of_input_line = read_line(ptr_file_in, &e)) != END_OF_FILE) {

		count_input_lines++;

		if (status_of_input_line == OK) {
			count_valid_lines++;

			if (add_buffer(&e, evs, count_lines_in_buffer) == BUFFER_ERROR) { 
				printf("Ошибка: Переполнение буфера\n"); 
				break; 
			}
			count_lines_in_buffer++;

			if (archive(count_lines_in_buffer) == FULL_OF_BUFFER) { 
				
				int in_archive = buffer_process(evs, evs_archive, count_lines_in_buffer, &total_duplicate); /* Количество строк для архивации текущего буфера */

				total_in_archive += in_archive;

				write_to_file(ptr_file_out, evs_archive, in_archive);

				count_lines_in_buffer = 0;
			}
		}
	}

	if (count_lines_in_buffer != 0) { 

		int in_archive = buffer_process(evs, evs_archive, count_lines_in_buffer, &total_duplicate); /* Количество строк для архивации текущего буфера */

		total_in_archive += in_archive;

		write_to_file(ptr_file_out, evs_archive, in_archive);
		
		count_lines_in_buffer = 0;
	}	
	
	fclose(ptr_file_in);
	fclose(ptr_file_out);

	printf("\nВсего строк: %d\n", count_input_lines);
	printf("Корректных строк: %d\n", count_valid_lines);
	printf("Всего заархивировано строк: %d\n", total_in_archive);
	printf("Отброшено дубликатов: %d\n", total_duplicate);

	return 0;
}