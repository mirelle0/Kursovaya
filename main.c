#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>
#include "functions.h"

int main(void)
{
    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");

    double threshold = Q_THRESHOLD;
    double choice;
    double x;
    Measurement measurement;

    printf("Добро пожаловать!\n");
    printf("Программа мониторинга активности катализатора реактора.\n");

    do
    {
        printf("\n--- МОНИТОРИНГ АКТИВНОСТИ КАТАЛИЗАТОРА ---\n");
        printf("1. Ручной ввод\n");
        printf("2. Изменить допустимое отклонение\n");
        printf("0. Выход\n");
        printf("Выберите действие: ");

        choice = read_double();

        if (!isfinite(choice) || choice < 0 ||
            choice > 2 || choice != (int)choice)
        {
            printf("Ошибка: неверный пункт меню.\n");
            continue;
        }

        if (choice == 1)
        {
            printf("Введите X (от 0 до 100): ");
            x = read_double();

            if (!isfinite(x) || x < X_MIN || x > X_MAX)
            {
                printf("Ошибка: некорректное значение X.\n");
                continue;
            }

            measurement.x = x;
            measurement.q = calculate_q(x);

            if (!isfinite(measurement.q))
            {
                printf("Невозможно вычислить Q по заданной формуле.\n");
                continue;
            }

            measurement.alarm = is_alarm(measurement.q, threshold);

            printf("\nРезультат расчёта:\n");
            printf("X = %.2f %%\n", measurement.x);
            printf("Q = %.2f\n", measurement.q);
            printf("Отклонение = %.2f\n",
                fabs(measurement.q - Q_NOMINAL));

            if (measurement.alarm == 0)
                printf("Состояние: НОРМА\n");
            else
                printf("Состояние: ТРЕВОГА\n");
        }
        else if (choice == 2)
        {
            printf("Введите новое допустимое отклонение: ");
            x = read_double();

            if (!isfinite(x) || x <= 0)
            {
                printf("Ошибка: значение должно быть положительным.\n");
                continue;
            }

            threshold = x;
            printf("Допустимое отклонение изменено: %.2f\n", threshold);
        }

    } while (choice != 0);

    printf("Завершение программы.\n");

    return 0;
}