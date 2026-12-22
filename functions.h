#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#define Q_NOMINAL 50.0
#define Q_THRESHOLD 10.0
#define X_BOUND_LOW 65.0
#define X_BOUND_HIGH 90.0
#define X_MIN 0.0
#define X_MAX 100.0
#define X_MID 77.5

typedef struct
{
    double x;
    double q;
    int alarm;
} Measurement;

double read_double(void);
double calculate_q(double x);
int is_alarm(double q, double threshold);

#endif