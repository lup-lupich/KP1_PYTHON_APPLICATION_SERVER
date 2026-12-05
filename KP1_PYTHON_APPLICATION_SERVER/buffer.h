/* Лупачев С.С. бТИИ-262 */

#ifndef BUFFER_H

/*
* SIZE_OF_BUFFER используется для определения размера буфера
* FULL_OF_BUFFER используется для обозначения полного буфера
* BUFFER_ERROR используется для обозначения ошибки переполнения буфера
* add_buffer() добавляет событие в буфер
* archive() проверяет, нужна ли архивация
* del_duplicate() удаляет дубликаты событий
* find_event() находит событие с максимальным количеством запросов
* sort_events() сортирует события
* buffer_process() обрабатывает события в буфере
*/

#define BUFFER_H
#include "event.h"
#define SIZE_OF_BUFFER 10
#define FULL_OF_BUFFER -7
#define BUFFER_ERROR -8

int add_buffer(Event* e, Event* evs, int i);
int archive(int count);
static int is_duplicate(Event* ev1, Event* ev2);
static int del_duplicate(Event* evs, Event* archive, int size);
static Event* find_event(Event* evs, Event* max_req_event, int size);
static Event* sort_events(Event* evs, int size);
int buffer_process(Event* evs, Event* archive, int count, int* duplicates);

#endif