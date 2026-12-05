/* Лупачев С.С. бТИИ-262 */

#ifndef OUTPUT_H

/* write_to_file() записывает данные в файл */

#define OUTPUT_H
#include <stdio.h>
#include "event.h"

void write_to_file(FILE* ptr_file, Event* evs, int size);

#endif