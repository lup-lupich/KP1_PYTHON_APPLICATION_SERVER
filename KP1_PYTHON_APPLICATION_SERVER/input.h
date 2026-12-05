/* Лупачев С.С. бТИИ-262 */

#ifndef INPUT_H

/*
* MAX_LINE используется для определения максимальной длины строки, которая может быть считана из файла
* END_OF_FILE используется для обозначения конца файла при чтении
* read_line() читает строку из файла и парсит её в структуру Event
*/

#define INPUT_H
#include <stdio.h>
#include "event.h"
#define MAX_LINE 100
#define END_OF_FILE 0

int read_line(FILE* file, Event* events);

#endif 