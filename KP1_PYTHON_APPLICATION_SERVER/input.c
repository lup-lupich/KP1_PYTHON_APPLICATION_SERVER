/* Лупачев С.С. бТИИ-262 */

/* Модуль чтения строки из файла */

#include <stdio.h>
#include "input.h"

/*
* Читает строку из файла
* file - указатель на начало файла, events - указатель на структуру Event
* Возвращает END_OF_FILE, если достигнут конец файла, иначе возвращает parse_line(line, events)
* Вызывает функцию parse_line()
*/
int read_line(FILE* file, Event* events) {

	char line[MAX_LINE];
	
	if (fgets(line, MAX_LINE, file) == NULL) return END_OF_FILE;

	return parse_line(line, events);
	
}