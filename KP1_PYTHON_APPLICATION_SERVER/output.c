/* Лупачев С.С. бТИИ-262 */

/* Модуль записи событий в файл */

#include <stdio.h>
#include "output.h"

/*
* Записывает события из массива структур в файл
* ptr_file - указатель на начало файла, evs - указатель на массив структур Event, size - количество событий
* Возвращает void
*/
void write_to_file(FILE* ptr_file, Event* evs, int size) {
	
	for (int i = 0; i < size; i++) {

		fprintf(ptr_file, "%02d:%02d %d %d %d\n", 
				evs[i].h, evs[i].m, evs[i].node, evs[i].requests, evs[i].errors);
	}

}