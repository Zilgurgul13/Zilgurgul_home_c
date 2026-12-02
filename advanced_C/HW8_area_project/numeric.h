#ifndef NUMERIC_H
#define NUMERIC_H

typedef double (*Function)(double);

/* Решает f(x) = g(x) бисекцией; число итераций возвращает через iterations. */
double root_with_iterations(Function f, Function g, double a, double b,
                            double eps, int *iterations);

/* Требуемый заданием интерфейс поиска корня. */
double root(Function f, Function g, double a, double b, double eps1);

/* Вычисляет интеграл функции на отрезке адаптивным методом Симпсона. */
double integral(Function f, double a, double b, double eps2);

#endif
