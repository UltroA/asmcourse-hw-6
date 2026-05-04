#include <stdio.h>
#include "help.h"

void print_help(void) {
  printf("Справка по работе с файлом integral\n");
  printf("Использование: ./integral [опция запуска]\n");
  printf("-h, --help - вывести это сообщение\n");
  printf("-r, --root - напечатать абсциссы точек пересечения кривых\n");
  printf("-i, --iterations - напечатать число итераций,\n\t\t   потребовавшихся на приближенное решение ");
  printf("уравнений при поиске точек пересечения\n");
  printf("-R, --test-root F1:F2:A:B:E:R, где F1,\n\t\t\t\tF2 — номера используемых функций, A, B, E — значения ");
  printf("параметров a, b, eps1 функции root,\n\t\t\t\tR - правильный ответ - протестировать функцию root\n");
  printf("-I, --test-integral F:A:B:E:R,\n  где F — номер используемой функции, A, B, E — значения параметров ");
  printf("a, b, eps2 функции integral,\n  R — правильный ответ - протестировать функцию integral\n");
}
