#include <stdio.h>
#include <math.h>
#include "utils/functinos.h"

/**
 * @brief Находит с точностью до eps1 корень уравнения f(x)=g(x) на отрезке [a, b]
 * @param f первая функция f(x)
 * @param g вторая функция g(x)
 * @param a левая граница отрезка
 * @param b правая граница отрезка
 * @param fl прозводная первой функция f(x)
 * @param gl прозводная второй функция g(x)
**/
static double root(
    double (*f)(double),
    double (*g)(double),
    double a,
    double b,
    double eps1,
    double (*fl)(double),
    double (*gl)(double)
)
{
    if (fl == NULL && gl == NULL) {
        while (fabs(b - a) > eps1) {
            a = a - (b - a) * fabs(f(a) - g(a)) / (fabs(f(b) - g(b)) - fabs(f(a) - g(a)));
            b = b - (a - b) * fabs(f(b) - g(b)) / (fabs(f(a) - g(a)) - fabs(f(b) - g(b)));
        }
    }
    return b;
}

int main(int argc, char* argv[]) {
   printf("%lf\n", root(f2, f3, 5, 6, 0.01, NULL, NULL));
   printf("%lf\n", f3(5.0));
   return 0;
}
