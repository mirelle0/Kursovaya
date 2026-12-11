#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>

#define Q_NOMINAL 50.0
#define Q_THRESHOLD 10.0
#define X_BOUND_LOW 65.0
#define X_BOUND_HIGH 90.0
#define X_MIN 0.0
#define X_MAX 100.0
#define X_MID 77.5
#define N 40

typedef struct
{
    double x;
    double q;
    int alarm;
    int status;
} Measurement;

typedef struct
{
    double sum;
    double max;
    double min;
    double prev_q;
    int count;
} Statistics;

double read_x(void);
Measurement read_measurement(FILE* file, double threshold);
double calculate_q(double x);
int is_alarm(double q, double threshold);
Statistics update_statistics(Statistics statistics, double q);

int main(void)
{
    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");
    double x;
    double threshold = Q_THRESHOLD;
    double choice;
    FILE* file;
    Measurement measurement;
    Statistics statistics;
    int count;
    int file_error;
    printf("Добро пожаловать!\n");
    printf("Программа мониторинга активности катализатора реактора.\n");
    do
    {
        printf("\n--- МОНИТОРИНГ АКТИВНОСТИ КАТАЛИЗАТОРА ---\n");
        printf("1. Ручной ввод\n");
        printf("2. Чтение измерений из файла\n");
        printf("3. Изменить допустимое отклонение\n");
        printf("0. Выход\n");
        printf("Выберите действие: ");
        choice = read_x();
        if (!isfinite(choice) || choice < 0 ||
            choice > 3 || choice != (int)choice)
        {
            printf("Ошибка: неверный пункт меню.\n");
            continue;
        }
        if (choice == 1)
        {
            printf("Введите X (от 0 до 100): ");
            x = read_x();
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
            printf("X = %.2f %%\n", measurement.x);
            printf("Q = %.2f\n", measurement.q);
            printf("Отклонение = %.2f\n", fabs(measurement.q - Q_NOMINAL));
            if (measurement.alarm == 0)
                printf("Состояние: НОРМА\n");
            else
                printf("Состояние: ТРЕВОГА\n");
        }
        else if (choice == 2)
        {
            file = fopen("input.txt", "r");
            if (file == NULL)
            {
                printf("Ошибка открытия файла input.txt.\n");
                continue;
            }
            printf("\n--- ОБРАБОТКА ФАЙЛА ---\n");
            count = 0;
            file_error = 0;
            statistics.sum = 0;
            statistics.max = 0;
            statistics.min = 0;
            statistics.prev_q = 0;
            statistics.count = 0;
            while (1)
            {
                measurement = read_measurement(file, threshold);
                if (measurement.status == 0)
                    break;
                if (measurement.status != 1)
                {
                    if (measurement.status == -2)
                        printf("Ошибка: X выходит за диапазон 0-100.\n");
                    else if (measurement.status == -3)
                        printf("Ошибка вычисления Q.\n");
                    else
                        printf("Ошибка: некорректная запись в файле.\n");
                    file_error = 1;
                    break;
                }
                if (count >= N)
                {
                    printf("Ошибка: количество измерений превышает 40.\n");
                    file_error = 1;
                    break;
                }
                count++;
                printf("\nИзмерение №%d:\n", count);
                printf("X = %.2f %%\n", measurement.x);
                printf("Q = %.2f\n", measurement.q);
                printf("Отклонение = %.2f\n", fabs(measurement.q - Q_NOMINAL));
                if (measurement.alarm == 0)
                    printf("Состояние: НОРМА\n");
                else
                    printf("Состояние: ТРЕВОГА\n");
                if (statistics.count < 15)
                    statistics = update_statistics(statistics, measurement.q);
            }
            if (ferror(file))
            {
                printf("Ошибка чтения файла.\n");
                file_error = 1;
            }
            fclose(file);
            if (count == 0 && !file_error)
                printf("Файл пустой. Измерения отсутствуют.\n");
            if (!file_error && count > 0)
            {
                printf("\nОбработка файла завершена.\n");
                printf("Количество обработанных измерений: %d\n", count);
                if (count < N)
                    printf("Предупреждение: получено меньше 40 измерений.\n");
                if (statistics.count == 15)
                {
                    printf("\n--- СТАТИСТИЧЕСКИЙ АНАЛИЗ ---\n");
                    printf("Средний абсолютный прирост: %.2f\n", statistics.sum / 14.0);
                    printf("Максимальный прирост: %.2f\n", statistics.max);
                    printf("Минимальный прирост: %.2f\n", statistics.min);
                }
                else
                    printf("Недостаточно данных для статистики первых 15 измерений.\n");
            }
        }
        else if (choice == 3)
        {
            printf("Введите новое допустимое отклонение: ");
            x = read_x();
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

double read_x(void)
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

Measurement read_measurement(FILE* file, double threshold)
{
    Measurement measurement;
    if (fscanf(file, "%lf", &measurement.x) != 1)
    {
        if (feof(file))
            measurement.status = 0;
        else
            measurement.status = -1;
        return measurement;
    }
    if (measurement.x < X_MIN || measurement.x > X_MAX)
    {
        measurement.status = -2;
        return measurement;
    }
    measurement.q = calculate_q(measurement.x);
    if (!isfinite(measurement.q))
    {
        measurement.status = -3;
        return measurement;
    }
    measurement.alarm = is_alarm(measurement.q, threshold);
    measurement.status = 1;
    return measurement;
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
        return 2.0 * (x - X_MID) + Q_NOMINAL;
    else
        return 0.25 * (x - X_BOUND_HIGH) * (x - X_BOUND_HIGH) + 55.0;
}

int is_alarm(double q, double threshold)
{
    if (fabs(q - Q_NOMINAL) > threshold)
        return 1;
    return 0;
}

Statistics update_statistics(Statistics statistics, double q)
{
    double increase;
    if (statistics.count > 0)
    {
        increase = fabs(q - statistics.prev_q);
        statistics.sum += increase;
        if (statistics.count == 1 || increase > statistics.max)
            statistics.max = increase;
        if (statistics.count == 1 || increase < statistics.min)
            statistics.min = increase;
    }
    statistics.prev_q = q;
    statistics.count++;
    return statistics;
}
