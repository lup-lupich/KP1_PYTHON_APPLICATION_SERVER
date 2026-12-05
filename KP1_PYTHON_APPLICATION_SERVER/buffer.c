/* Лупачев С.С. бТИИ-262 */

/* Модуль обработки буфера событий */

#include <stdio.h>
#include <stdlib.h>
#include "buffer.h"

/*
* Добавляет событие в буфер
* e - указатель на добавляемое событие, evs - указатель на массив событий, i - индекс события в буфере
* Возвращает BUFFER_ERROR, если буфер переполнен, иначе возвращает OK
* Заполняет массив событий evs новым событием e
*/
int add_buffer(Event* e, Event* evs, int i) {

	if (i >= SIZE_OF_BUFFER) return BUFFER_ERROR;

	evs[i] = *e;

	return OK;
}

/*
* Проверяет, нужна ли архивация буфера
* count - текущее количество событий в буфере
* Возвращает FULL_OF_BUFFER, если буфер заполнен на 80%, иначе возвращает OK
*/
int archive(int count) {

	if (count >= (int)(SIZE_OF_BUFFER * 0.8)) return FULL_OF_BUFFER;
	
	return OK;	
}

/*
* Проверяет, является ли одно событие дубликатом другого
* ev1 - указатель на первое событие, ev2 - указатель на второе событие
* Возвращает 1, если события являются дубликатами, иначе возвращает 0
*/
static int is_duplicate(Event* ev1, Event* ev2) {
	if ((ev1->node == ev2->node) && (ev1->requests == ev2->requests) 
		&& abs((((ev2->h * 60 + ev2->m) - (ev1->h * 60 + ev1->m)))) <= 10) return 1;
	return 0;
}

/*
* Удаляет дубликаты событий
* evs - указатель на буфер событий, archive - указатель на массив для архивации, size - количество событий в буфере
* Возвращает количество событий в массиве archive
* Записывает в массив событий для архивации, не меняя буфер
* Вызывает функцию is_duplicate()
*/
static int del_duplicate(Event* evs, Event* archive, int size) {

	int size_archive = 0;

	for (int i = 0; i < size; i++) {

		int flag = 0;

		for (int j = 0; j < size_archive; j++) {

			if (is_duplicate(&evs[i], &archive[j])) { flag = 1; break; }
		}

		if (flag == 0) { archive[size_archive] = evs[i]; size_archive++; }
	}

	return size_archive;
}

/*
* Находит событие с максимальным количеством requests
* evs - указатель на массив событий в архиве, max_req_event - указатель на структуру Event, size - количество событий в архиве
* Возвращает указатель на событие с максимальным количеством requests
* Заполняет структуру max_req_event событием с максимальным количеством requests
*/
static Event* find_event(Event* evs, Event* max_req_event, int size) {

	int maximum = evs[0].requests;
	*max_req_event = evs[0];

	for (int i = 1; i < size; i++) {

		if (evs[i].requests > maximum) { 
			maximum = evs[i].requests;  
			*max_req_event = evs[i]; 
		}
	}

	return max_req_event;
}

/*
* Сортирует события по времени по возрастанию
* evs - указатель на массив событий в архиве, size - количество событий в архиве
* Возвращает указатель на отсортированный массив событий
* Сортирует массив событий в архиве
*/
static Event* sort_events(Event* evs, int size) {

	for (int i = 0; i < size - 1; i++) {

		int min = evs[i].h * 60 + evs[i].m;

		for (int k = i + 1; k < size; k++) {

			if ((evs[k].h * 60 + evs[k].m) <= min) {

				min = evs[k].h * 60 + evs[k].m;
				Event temp = evs[k];
				evs[k] = evs[i];
				evs[i] = temp;
			}
		}
	}

	return evs;
}

/*
* Обрабатывает события в буфере
* evs - указатель на буфер событий, archive - указатель на массив для архивации, count - количество событий в буфере, duplicates - указатель на переменную для подсчета дубликатов
* Возвращает количество событий в массиве archive
* Изменяет переменную duplicates, увеличивая ее на количество удаленных дубликатов
* Выводит в консоль событие с максимальным количеством requests и количество событий в архиве
* Вызывает функции del_duplicate(), find_event() и sort_events()
*/
int buffer_process(Event* evs, Event* archive, int count, int* duplicates) {
	
	Event max_req_event;

	int new_count = del_duplicate(evs, archive, count);

	*duplicates += count - new_count;

	find_event(archive, &max_req_event, new_count);

	printf("Событие с максимальным количеством requests: {%.2d:%.2d %d %d %d}\n", 
			max_req_event.h, max_req_event.m, max_req_event.node, max_req_event.requests, max_req_event.errors);

	sort_events(archive, new_count);

	printf("Архивация %d событий\n", new_count); 
		
	return new_count;
}