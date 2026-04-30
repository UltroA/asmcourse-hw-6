#include <stdio.h>
#include "help.h"

void print_help(void) {
  printf("Справка по работе с файлом integral\n");
  printf("Использование: ./integral [опция запуска]");
  printf("--help и -h для вызова справки\n");
  printf("--root и -r печатают абсциссы точек пересечения кривых\n");
  printf("--iterations и -i, выводит число итераций, потребовавшихся на приближенное\n\t\t   решение уравнений при поиске точек пересечения\n");
  printf("--test-root (и -R) F1:F2:A:B:E:R, которые позволяют протестировать функцию root\n");
}
