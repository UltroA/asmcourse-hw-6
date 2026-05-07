#include "functinos.h"
#include <stdio.h>

/*
* Импортирование функций из nasm
*/

extern double f1(double x);
extern double f2(double x);
extern double f3(double x);

// Производные функций

#ifdef NEWTON
extern double fl1(double x);
extern double fl2(double x);
extern double fl3(double x);
#endif
