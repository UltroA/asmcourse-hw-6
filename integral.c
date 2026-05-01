#include <stdio.h>
#include <math.h>
#include <getopt.h>
#include "utils/functinos.h"
#include "utils/help.h"

#define EPS1 0.01
#define EPS2 0.01

static struct option long_options[] = {
    {"help", no_argument, 0, 'h'},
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
) {
    if (fl == NULL && gl == NULL) {
        double fa = f(a) - g(a);
        double fb = f(b) - g(b);
        double c, fc;
        int side = 0;

        while (fabs(b - a) > eps1) {
            c = a - fa * (b - a) / (fb - fa);
            fc = f(c) - g(c);

            if (fa * fc < 0) {
                b = c;
                fb = fc;
                if (side == 1) fa /= 2;
                side = 1;
            } else {
                a = c;
                fa = fc;
                if (side == -1) fb /= 2;
                side = -1;
            }
        }
        return (a + b) / 2.0;
    }
    return (a + b) / 2.0;
}

/**
 * @brief Функция нахождения значения определенного интеграла функции на отрезке от a до b
 * @param f математическая функция
 * @param a левая граница отрезка
 * @param b правая граница отрезка
 * @param eps2 погрешность вычислений
 * @param eps
**/
static double integral(
    double (*f)(double),
    double a,
    double b,
    double eps2
) {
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

static void soultion(void) {
    double a = root(f1, f3, 1, 10, EPS1, NULL, NULL);
    double b = root(f1, f2, 0, 10, EPS1, NULL, NULL);
    double c = root(f3, f2, 1, 10, EPS1, NULL, NULL);
    double Sf1 = integral(f1, a, b, EPS2);
    double Sf2 = integral(f2, c, b, EPS2);
    double Sf3 = integral(f3, a, c, EPS2);
    double ex = Sf1 - Sf2 - Sf3;
    printf("%lf\n", ex);
}

int main(int argc, char *argv[]) {
    int opt_index = 0, c;
    while ((c = getopt_long(argc, argv, "h", long_options, &opt_index)) != -1) {
        switch (c) {
            case 'h':
                print_help();
            default:
        }
    }
    soultion();

    return 0;
}
