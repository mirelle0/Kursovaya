#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include "functions.h"

double read_double(void)
{
    double x;
    int c;

    if (scanf("%lf", &x) != 1)
    {
        while ((c = getchar()) != '\n' && c != EOF)
        {
        }
        return NAN;
    }

    return x;
}

double calculate_q(double x)
{
    if (x < X_BOUND_LOW)
    {
        if (x - X_BOUND_LOW + 1.0 < 0)
            return NAN;

        return 6.0 * sqrt(x - X_BOUND_LOW + 1.0) + 5.0;
    }
    else if (x <= X_BOUND_HIGH)
    {
        return 2.0 * (x - X_MID) + Q_NOMINAL;
    }
    else
    {
        return 0.25 * (x - X_BOUND_HIGH) *
            (x - X_BOUND_HIGH) + 55.0;
    }
}

int is_alarm(double q, double threshold)
{
    if (fabs(q - Q_NOMINAL) > threshold)
        return 1;

    return 0;
}