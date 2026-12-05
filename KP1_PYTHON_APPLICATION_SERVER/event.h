/* Лупачев С.С. бТИИ-262 */

#ifndef EVENT_H

/*
* ERROR_HOUR используется для обозначения ошибки при вводе часа (значение вне диапазона 0-23)
* ERROR_MINUTE используется для обозначения ошибки при вводе минут (значение вне диапазона 0-59)
* ERROR_NODE используется для обозначения ошибки при вводе номера узла (отрицательное значение)
* ERROR_REQUESTS используется для обозначения ошибки при вводе количества запросов (отрицательное значение)
* ERROR_ERRORS используется для обозначения ошибки при вводе количества ошибок (отрицательное значение)
* ERROR_FORMAT используется для обозначения ошибки формата строки
* OK используется для обозначения корректной строки ввода
* check_input_line() проверяет корректность сообщения
* parse_line() парсит строку в структуру Event
*/

#define EVENT_H

typedef struct {
	int h;
	int m;
	int node;
	int requests;
	int errors;
} Event;

#define ERROR_HOUR -1
#define ERROR_MINUTE -2
#define ERROR_NODE -3
#define ERROR_REQUESTS -4
#define ERROR_ERRORS -5
#define ERROR_FORMAT -6
#define OK 1

static int check_input_line(Event* events);
int parse_line(const char* line, Event* events);

#endif