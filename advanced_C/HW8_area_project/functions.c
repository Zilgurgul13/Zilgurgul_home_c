#include "functions.h"

double f1(double x)
{
    return 0.6 * x + 3.0;
}

double f2(double x)
{
    double shifted_x = x - 2.0;
    return shifted_x * shifted_x * shifted_x - 1.0;
}

double f3(double x)
{
    return 3.0 / x;
}

double difference_12(double x)
{
    return f1(x) - f2(x);
}

double difference_13(double x)
{
    return f1(x) - f3(x);
}

double difference_23(double x)
{
    return f2(x) - f3(x);
}
