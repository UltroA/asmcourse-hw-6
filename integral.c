#include <stdio.h>
#include <math.h>
#include <getopt.h>
#include "utils/functinos.h"
#include "utils/help.h"

static struct option long_options[] = {
        {"help", no_argument,       0, 'h'},
        {"root", required_argument, 0, 'r'},
        {0, 0, 0, 0}
};

/**
 * @brief Находит с точностью до eps1 корень уравнения f(x)=g(x) на отрезке [a, b]
 * @param f первая функция f(x)
 * @param g вторая функция g(x)
 * @param a левая граница отрезка
 * @param b правая граница отрезка
 * @param eps1 погрешность вычислений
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

/*
* @brief Функция нахождения значения определенного интеграла функции на отрезке от a до b
* @param f математическая функция
* @param a левая граница отрезка
* @param b правая граница отрезка
* @param eps2 погрешность вычислений
* @param eps
*/

static double integral (
  double (*f)(double),
  double a,
  double b,
  double eps2
)
{
  double l = 0, r = 2 * eps2;
  double h, s;
  for (unsigned n = 1; fabs(r - l) > eps2; n *= 2) {
    l = r;
    h = (b - a) / n;
    s = -(f(a) + f(b)) / 2;
    for (int i = 0; i <= n; ++i)
        s += f(a + i * h);
      r = s * h;
  }

  return r;
}

int main(int argc, char* argv[]) {
  int opt_index = 0, c;
  while ((c = getopt_long(argc, argv, "h", long_options, &opt_index)) != -1) {
    switch (c) {
      case 'h':
      print_help();
      return 0;
      case 'r':
      printf("%lf\n", root(f1, f2, 1, 10, 0.01, NULL, NULL));
      default:
        printf("%lf\n", integral(f1, 1, 3, 0.03));
        return 0;
    }
  }
  return 0;
}
