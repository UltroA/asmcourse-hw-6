#include <stdio.h>
#include <math.h>
#include <getopt.h>
#include "utils/functinos.h"
#include "utils/help.h"

#define EPS1 0.00001
#define EPS2 0.00001

#ifndef ROOT_A
#define ROOT_A 0.00001
#endif
#ifndef ROOT_B
#define ROOT_B 10.0
#endif

/**
* @brief Таблица длинных опций командной строки для getopt_long
**/
static struct option long_options[] = {
    {"help", no_argument, 0, 'h'},
    {"root", no_argument, 0, 'r'},
    {"iterations", no_argument, 0, 'i'},
    {"test-root", required_argument, 0, 'R'},
    {"test-integral", required_argument, 0, 'I'},
    {0, 0, 0, 0}
};

// Число итераций, потребовавшихся в последнем вызове root()
static int last_root_iters = 0;

/**
* Тестовые функции (не используются в основной задаче)
**/

/**
* @brief Тестовая функция: sin(x)
**/
static double tf1(double x) { return sin(x); }

/**
* @brief Тестовая функция: cos(x)
**/
static double tf2(double x) { return cos(x); }

/**
* @brief Тестовая функция: x^2
**/
static double tf3(double x) { return x * x; }

/**
* @brief Функция вызова заранее созданных функций
* @param n номер заранее заданной функции (1-3 — целевые, 4-6 — тестовые)
**/
static double (*get_func(int n))(double) {
    switch (n) {
        case 1: return f1;
        case 2: return f2;
        case 3: return f3;
        case 4: return tf1;
        case 5: return tf2;
        case 6: return tf3;
        default: return NULL;
    }
}

// Производные тестовых функций
#ifdef NEWTON
/**
* @brief Тестовая функция: sin(x)
**/
static double tfl1(double x) { return cos(x); }

/**
* @brief Тестовая функция: cos(x)
**/
static double tfl2(double x) { return -sin(x); }

/**
* @brief Тестовая функция: x^2
**/
static double tfl3(double x) { return 2 * x; }
/**
* @brief Функция вызова заранее созданных производный
* @param n номер заранее заданной функции (1-3 — целевые, 4-6 — тестовые)
**/
static double (*getl_func(int n))(double) {
    switch (n) {
        case 1: return fl1;
        case 2: return fl2;
        case 3: return fl3;
        case 4: return tfl1;
        case 5: return tfl2;
        case 6: return tfl3;
        default: return NULL;
    }
}
#endif

static double find_bracket(
    double (*f)(double),
    double (*g)(double),
    double a,
    double b,
    double *out_a,
    double *out_b
) {
    int N = 1000;
    double h = (b - a) / N;
    double prev = f(a) - g(a);
    for (int i = 1; i <= N; i++) {
        double x = a + i * h;
        double cur = f(x) - g(x);
        if (isfinite(prev) && isfinite(cur) && prev * cur < 0) {
            *out_a = x - h;
            *out_b = x;
            return 1;
        }
        prev = cur;
    }
    return 0;
}

/**
 * @brief Находит с точностью до eps1 корень уравнения f(x)=g(x) на отрезке [a, b]
 * методом хорд (секущих). Число итераций сохраняется в last_root_iters.
 * @param f первая функция f(x)
 * @param g вторая функция g(x)
 * @param a левая граница отрезка
 * @param b правая граница отрезка
 * @param eps1 погрешность вычислений
**/
static double root(
    double (*f)(double),
    double (*g)(double),
    double a,
    double b,
    double eps1
#ifdef NEWTON
    , double (*fl)(double)
            , double (*gl)(double)
#endif
) {
#ifdef NEWTON
    double fa_g = f(a) - g(a);
    double x = (a + b) / 2.0;
    double fx_val, fxl_val, x_next = (a + b) / 2.0;
    int n = 0;

    while (fabs(b - a) > eps1) {
        fx_val = f(x) - g(x);
        if (fabs(fx_val) < 1e-12) {
            last_root_iters = n;
            return x;
        }

        fxl_val = fl(x) - gl(x);
        if (fabs(fxl_val) > 1e-12)
            x_next = x - fx_val / fxl_val;

        if (fabs(fxl_val) <= 1e-12 || x_next < a || x_next > b)
            x_next = (a + b) / 2.0;

        x = x_next;

        double fx_new = f(x) - g(x);
        if (fa_g * fx_new < 0) {
            b = x;
        } else {
            a = x;
            fa_g = fx_new;
        }
        n++;
    }

    last_root_iters = n;
    return (a + b) / 2.0;

#else
    double fa = f(a) - g(a);
    double fb = f(b) - g(b);
    double c, fc;
    int side = 0;
    int n = 0;

    while (fabs(b - a) > eps1) {
        c = a - fa * (b - a) / (fb - fa);
        fc = f(c) - g(c);
        n++;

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

    last_root_iters = n;
    return (a + b) / 2.0;
#endif
}

/**
 * @brief Функция нахождения значения определенного интеграла функции на отрезке от a до b
 * @param f математическая функция
 * @param a левая граница отрезка
 * @param b правая граница отрезка
 * @param eps2 погрешность вычислений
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

/**
* @brief Функция для тестирования правильности поиска корней уравнения типа g(x) = f(x)
* @param arg аргументы запуска программы
**/
static void test_root(const char *arg) {
    int f1n, f2n;
    double a, b, eps, ref;
    sscanf(arg, "%d:%d:%lf:%lf:%lf:%lf", &f1n, &f2n, &a, &b, &eps, &ref);
#ifdef NEWTON
    double res = root(get_func(f1n), get_func(f2n), a, b, eps, getl_func(f1n), getl_func(f2n));
#else
    double res = root(get_func(f1n), get_func(f2n), a, b, eps);
#endif
    double abs_err = fabs(res - ref);
    double rel_err = fabs(abs_err / ref);
    printf("%lf %lf %lf\n", res, abs_err, rel_err);
}


/**
* @brief Функция для тестирования правильности поиска определенного интеграла функции
* @param arg аргументы запуска программы
**/
static void test_integral(const char *arg) {
    int fn;
    double a, b, eps, ref;
    sscanf(arg, "%d:%lf:%lf:%lf:%lf", &fn, &a, &b, &eps, &ref);
    double res = integral(get_func(fn), a, b, eps);
    double abs_err = fabs(res - ref);
    double rel_err = fabs(abs_err / ref);
    printf("%lf %lf %lf\n", res, abs_err, rel_err);
}


/**
* @brief Выводит ответ на вопрос задачи
* @param print_roots нужно ли выводить корни уравнений
* @param print_iters нужно ли выводить количество операций для интегралов
**/
static void soultion(int print_roots, int print_iters) {
    double ra, rb;

#ifdef NEWTON
    find_bracket(f1, f3, ROOT_A, ROOT_B, &ra, &rb);
    double a = root(f1, f3, ra, rb, EPS1, fl1, fl3);
    int ia = last_root_iters;
    find_bracket(f1, f2, ROOT_A, ROOT_B, &ra, &rb);
    double b = root(f1, f2, ra, rb, EPS1, fl1, fl2);
    int ib = last_root_iters;
    find_bracket(f3, f2, ROOT_A, ROOT_B, &ra, &rb);
    double c = root(f3, f2, ra, rb, EPS1, fl3, fl2);
    int ic = last_root_iters;
#else
    find_bracket(f1, f3, ROOT_A, ROOT_B, &ra, &rb);
    double a = root(f1, f3, ra, rb, EPS1);
    int ia = last_root_iters;
    find_bracket(f1, f2, ROOT_A, ROOT_B, &ra, &rb);
    double b = root(f1, f2, ra, rb, EPS1);
    int ib = last_root_iters;
    find_bracket(f3, f2, ROOT_A, ROOT_B, &ra, &rb);
    double c = root(f3, f2, ra, rb, EPS1);
    int ic = last_root_iters;
#endif

    if (print_roots)
        printf("%lf %lf %lf\n", a, b, c);
    if (print_iters)
        printf("%d %d %d\n", ia, ib, ic);

    double Sf1 = integral(f1, a, b, EPS2);
    double Sf2 = integral(f2, c, b, EPS2);
    double Sf3 = integral(f3, a, c, EPS2);
    double ex = Sf1 - Sf2 - Sf3;
    printf("%lf\n", ex);
}

int main(int argc, char *argv[]) {
    int opt_index = 0, c;
    int print_roots = 0, print_iters = 0;
    while ((c = getopt_long(argc, argv, "hriR:I:", long_options, &opt_index)) != -1) {
        switch (c) {
            case 'h':
                print_help();
                return 0;
            case 'r':
                print_roots = 1;
                break;
            case 'i':
                print_iters = 1;
                break;
            case 'R':
                test_root(optarg);
                return 0;
            case 'I':
                test_integral(optarg);
                return 0;
            default:
                break;
        }
    }
    soultion(print_roots, print_iters);

    return 0;
}
