#include "functions.h"
#include "numeric.h"
#include "tests.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

/* Печатает краткую справку по ключам программы. */
static void print_help(const char *program_name)
{
    printf("Использование: %s [опции]\n", program_name);
    printf("Опции:\n");
    printf("  --help            показать справку\n");
    printf("  --intersections   вывести абсциссы точек пересечения\n");
    printf("  --iterations      вывести число итераций метода бисекции\n");
    printf("  --test            выполнить тесты root и integral\n");
}

int main(int argc, char **argv)
{
#ifdef _WIN32
    /* Русский вывод в Windows-консоли печатается в кодировке UTF-8. */
    SetConsoleOutputCP(CP_UTF8);
#endif

    int show_intersections = 0;
    int show_iterations = 0;
    int test_mode = 0;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--help") == 0) {
            print_help(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "--intersections") == 0) {
            show_intersections = 1;
        } else if (strcmp(argv[i], "--iterations") == 0) {
            show_iterations = 1;
        } else if (strcmp(argv[i], "--test") == 0) {
            test_mode = 1;
        } else {
            fprintf(stderr, "Неизвестная опция: %s\n", argv[i]);
            print_help(argv[0]);
            return 1;
        }
    }

    if (test_mode) {
        return run_numeric_tests();
    }

    const double eps_root = 1e-10;
    const double eps_integral = 1e-8;
    int iterations_12 = 0;
    int iterations_23 = 0;
    int iterations_31 = 0;

    /* Скобки изолируют три пересечения, ограничивающие искомую область. */
    double x12 = root_with_iterations(f1, f2, 3.0, 5.0,
                                      eps_root, &iterations_12);
    double x23 = root_with_iterations(f2, f3, 3.0, 4.0,
                                      eps_root, &iterations_23);
    double x31 = root_with_iterations(f3, f1, 0.5, 1.0,
                                      eps_root, &iterations_31);

    if (!isfinite(x12) || !isfinite(x23) || !isfinite(x31)) {
        fprintf(stderr, "Не удалось найти точки пересечения на заданных отрезках.\n");
        return 1;
    }

    /* Верхняя граница области — f1; нижняя меняется с f3 на f2 в x23. */
    double area = integral(difference_13, x31, x23, eps_integral) +
                  integral(difference_12, x23, x12, eps_integral);

    if (!isfinite(area)) {
        fprintf(stderr, "Не удалось вычислить площадь.\n");
        return 1;
    }

    if (show_intersections) {
        printf("f1 = f2: x = %.10f\n", x12);
        printf("f2 = f3: x = %.10f\n", x23);
        printf("f3 = f1: x = %.10f\n", x31);
    }
    if (show_iterations) {
        printf("Итераций для f1 = f2: %d\n", iterations_12);
        printf("Итераций для f2 = f3: %d\n", iterations_23);
        printf("Итераций для f3 = f1: %d\n", iterations_31);
    }

    printf("Площадь: %.10f\n", area);
    return 0;
}
