#include "numeric.h"

#include <math.h>
#include <stddef.h>

/* Рабочие данные и параметры передаются аргументами; глобальных переменных нет. */
double root_with_iterations(Function f, Function g, double a, double b,
                            double eps, int *iterations)
{
    double left_value = f(a) - g(a);
    double right_value = f(b) - g(b);
    int count = 0;

    if (iterations != NULL) {
        *iterations = 0;
    }
    if (eps <= 0.0 || !isfinite(left_value) || !isfinite(right_value) ||
        left_value * right_value > 0.0) {
        return NAN;
    }
    if (left_value == 0.0) {
        return a;
    }
    if (right_value == 0.0) {
        return b;
    }

    while ((b - a) / 2.0 > eps) {
        double middle = a + (b - a) / 2.0;
        double middle_value = f(middle) - g(middle);
        ++count;

        if (!isfinite(middle_value)) {
            return NAN;
        }
        if (middle_value == 0.0) {
            a = middle;
            b = middle;
            break;
        }
        if ((left_value < 0.0) != (middle_value < 0.0)) {
            b = middle;
            right_value = middle_value;
        } else {
            a = middle;
            left_value = middle_value;
        }
    }

    (void)right_value;
    if (iterations != NULL) {
        *iterations = count;
    }
    return a + (b - a) / 2.0;
}

double root(Function f, Function g, double a, double b, double eps1)
{
    return root_with_iterations(f, g, a, b, eps1, NULL);
}

static double simpson(Function f, double a, double b)
{
    double middle = a + (b - a) / 2.0;
    return (b - a) * (f(a) + 4.0 * f(middle) + f(b)) / 6.0;
}

static double adaptive_simpson(Function f, double a, double b, double eps,
                               double whole, int depth)
{
    double middle = a + (b - a) / 2.0;
    double left = simpson(f, a, middle);
    double right = simpson(f, middle, b);
    double correction = left + right - whole;

    if (depth <= 0 || fabs(correction) <= 15.0 * eps) {
        return left + right + correction / 15.0;
    }
    return adaptive_simpson(f, a, middle, eps / 2.0, left, depth - 1) +
           adaptive_simpson(f, middle, b, eps / 2.0, right, depth - 1);
}

double integral(Function f, double a, double b, double eps2)
{
    if (eps2 <= 0.0 || !isfinite(a) || !isfinite(b)) {
        return NAN;
    }
    if (a == b) {
        return 0.0;
    }
    if (a > b) {
        return -integral(f, b, a, eps2);
    }
    return adaptive_simpson(f, a, b, eps2, simpson(f, a, b), 30);
}
