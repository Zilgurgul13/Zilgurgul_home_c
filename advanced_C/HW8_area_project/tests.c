#include "numeric.h"
#include "tests.h"

#include <math.h>
#include <stdio.h>

static double square(double x)
{
    return x * x;
}

static double one(double x)
{
    (void)x;
    return 1.0;
}

int run_numeric_tests(void)
{
    const double eps = 1e-8;
    int iterations = 0;
    double found_root = root_with_iterations(square, one, 0.0, 2.0,
                                             eps, &iterations);
    double found_integral = integral(square, 0.0, 1.0, eps);
    int root_ok = isfinite(found_root) && fabs(found_root - 1.0) <= eps;
    int integral_ok = isfinite(found_integral) &&
                      fabs(found_integral - 1.0 / 3.0) <= eps;

    printf("Тест root:     %s (x = %.10f, итераций: %d)\n",
           root_ok ? "пройден" : "ОШИБКА", found_root, iterations);
    printf("Тест integral: %s (значение = %.10f; ожидается 0.3333333333)\n",
           integral_ok ? "пройден" : "ОШИБКА", found_integral);

    return root_ok && integral_ok ? 0 : 1;
}
