#include <stdio.h>
#include <math.h>
#include <time.h>
#include "funcs.h"

/*
Математичний рівень:
Обчислення значення заданої функції (варіант 17):
f(x) = (x + 125)^3 - 45*x - 18.

Алгоритмічний рівень:
Підставити аргумент x у формулу та обчислити результат.

Програмний рівень:
Функція типу double приймає параметр x типу double.
Функція pow() підносить вираз до третього степеня,
а return повертає обчислене значення.
*/
double math_function(double x)
{
    return pow(x + 125.0, 3.0) - 45.0 * x - 18.0;
}

/*
Математичний рівень:
Обчислення першої похідної заданої функції:
f'(x) = 3*(x + 125)^2 - 45.

Алгоритмічний рівень:
Підставити значення x у формулу першої похідної.

Програмний рівень:
Функція типу double приймає аргумент x та повертає
результат обчислення за допомогою оператора return.
*/
double derivative_function(double x)
{
    return 3.0 * pow(x + 125.0, 2.0) - 45.0;
}

/*
Математичний рівень:
Обчислення другої похідної заданої функції:
f''(x) = 6*(x + 125).

Алгоритмічний рівень:
Підставити значення x у формулу другої похідної.

Програмний рівень:
Функція типу double приймає аргумент x та повертає
обчислене значення.
*/
double second_derivative_function(double x)
{
    return 6.0 * (x + 125.0);
}

/*
Математичний рівень:
Перевірка наявності одного кореня на проміжку [a; b].
Для цього функція повинна змінювати знак на кінцях проміжку,
а її перша похідна повинна зберігати знак на всьому проміжку.

Алгоритмічний рівень:
Обчислити f(a), f(b) та значення першої похідної на кінцях.
Врахувати екстремум похідної в точці x = -125, якщо він потрапляє
у проміжок [a; b]. Перевірити зміну знака функції та знак похідної.

Програмний рівень:
Функція типу int викликає math_function() та
derivative_function(), використовує if і повертає 1 або 0.
*/
int check_isolation_interval(double a, double b)
{
    double fa = math_function(a);
    double fb = math_function(b);
    double da = derivative_function(a);
    double db = derivative_function(b);
    double min_derivative = (da < db) ? da : db;
    double max_derivative = (da > db) ? da : db;

    if (!isfinite(fa) || !isfinite(fb) ||
        !isfinite(da) || !isfinite(db))
    {
        printf("Error: function values on the interval are not finite.\n");
        return 0;
    }

    printf("\nInterval [%.10lf; %.10lf]\n", a, b);
    printf("f(a) = %.10lf, f(b) = %.10lf\n", fa, fb);
    printf("f'(a) = %.10lf, f'(b) = %.10lf\n", da, db);

    if (fa != 0.0 && fb != 0.0 &&
        !((fa < 0.0 && fb > 0.0) || (fa > 0.0 && fb < 0.0)))
    {
        printf("Error: f(a) and f(b) must have opposite signs.\n");
        return 0;
    }

    /* Для цієї функції f'(x) має мінімум у точці x = -125. */
    if (a <= -125.0 && b >= -125.0)
    {
        double d_ext = derivative_function(-125.0);
        if (d_ext < min_derivative)
            min_derivative = d_ext;
        if (d_ext > max_derivative)
            max_derivative = d_ext;
    }

    if (!((min_derivative >= 0.0 && max_derivative > 0.0) ||
          (max_derivative <= 0.0 && min_derivative < 0.0)))
    {
        printf("Error: f'(x) does not keep one sign on the interval.\n");
        printf("The uniqueness of the root is not confirmed.\n");
        return 0;
    }

    printf("The function is monotonic; one root is isolated.\n");
    return 1;
}

/*
Математичний рівень:
Перевірка сталості знака другої похідної на проміжку [a; b].
Ця умова використовується для вибору нерухомого кінця
у реалізації методу хорд.

Алгоритмічний рівень:
Обчислити f''(a) та f''(b) і перевірити, чи мають вони
однаковий ненульовий знак.

Програмний рівень:
Функція типу int викликає second_derivative_function(),
використовує if та повертає 1 або 0.
*/
int check_chord_conditions(double a, double b)
{
    double f2a = second_derivative_function(a);
    double f2b = second_derivative_function(b);

    if (!isfinite(f2a) || !isfinite(f2b) ||
        !((f2a > 0.0 && f2b > 0.0) ||
          (f2a < 0.0 && f2b < 0.0)))
    {
        printf("The second derivative does not keep one non-zero sign.\n");
        return 0;
    }

    printf("The second derivative keeps one sign.\n");
    return 1;
}

/*
Математичний рівень:
Вибір способу продовження наближеного розв'язання,
якщо кількість ітерацій досягла встановленого ліміту.

Алгоритмічний рівень:
Запропонувати продовжити ще на один блок ітерацій,
продовжувати до досягнення точності або зупинити обчислення.

Програмний рівень:
Функція типу int виводить меню за допомогою printf(),
зчитує вибір через scanf() та повертає номер вибраної дії.
*/
int continue_calculation(int current_iterations, int block_size)
{
    int choice;

    printf("\nReached %d iterations.\n", current_iterations);
    printf("1 - Continue for another %d iterations\n", block_size);
    printf("2 - Continue until the required accuracy is reached\n");
    printf("3 - Stop and show the intermediate result\n");

    do
    {
        printf("Your choice: ");
        if (scanf("%d", &choice) != 1)
            return 3;
    }
    while (choice < 1 || choice > 3);

    return choice;
}

/*
Математичний рівень:
Знаходження кореня рівняння f(x) = 0 методом половинного
ділення. На кожній ітерації довжина проміжку зменшується вдвічі.

Алгоритмічний рівень:
Обчислити середину проміжку та значення функції в ній.
Залишити половину проміжку, на кінцях якої функція має
протилежні знаки. Повторювати до досягнення точності.

Програмний рівень:
Функція типу double використовує цикл while, оператори if,
math_function(), fabs() та clock(). Повертає знайдений корінь.
*/
double bisection_method(double a, double b, double epsilon,
                        int max_iterations)
{
    double x = (a + b) / 2.0;
    double fa = math_function(a);
    double fb = math_function(b);
    double fx = 0.0;
    double elapsed;
    int iterations = 0;
    int current_limit = max_iterations;
    int unlimited = 0;
    int interrupted = 0;
    int choice;
    clock_t start_time = clock();

    if (fa == 0.0)
        x = a;
    else if (fb == 0.0)
        x = b;
    else
    {
        while (1)
        {
            x = (a + b) / 2.0;
            fx = math_function(x);
            iterations++;

            if (fx == 0.0 || (b - a) / 2.0 <= epsilon)
                break;

            if ((fa < 0.0 && fx > 0.0) || (fa > 0.0 && fx < 0.0))
            {
                b = x;
            }
            else
            {
                a = x;
                fa = fx;
            }

            if (!unlimited && iterations >= current_limit)
            {
                choice = continue_calculation(iterations, max_iterations);

                if (choice == 1)
                    current_limit += max_iterations;
                else if (choice == 2)
                    unlimited = 1;
                else
                {
                    interrupted = 1;
                    break;
                }
            }
        }
    }

    elapsed = (double)(clock() - start_time) / CLOCKS_PER_SEC;

    printf("\n--- Bisection method ---\n");
    if (interrupted)
        printf("Calculation stopped by the user. Intermediate result:\n");
    printf("Root x = %.12lf\n", x);
    printf("f(x) = %.12lf\n", math_function(x));
    printf("Iterations = %d\n", iterations);
    printf("Time = %.6lf seconds\n", elapsed);

    if (interrupted)
        return NAN;

    return x;
}

/*
Математичний рівень:
Знаходження кореня рівняння f(x) = 0 методом хорд.
Один кінець проміжку залишається нерухомим, а інший
послідовно наближається до кореня.

Алгоритмічний рівень:
Вибрати нерухомий кінець за знаками f(x) та f''(x).
Обчислювати нові точки перетину хорди з віссю абсцис
і перевіряти різницю між сусідніми наближеннями.

Програмний рівень:
Функція типу double використовує цикл while, оператори if,
math_function(), second_derivative_function(), fabs() та clock().
Повертає знайдений корінь.
*/
double chord_method(double a, double b, double epsilon,
                    int max_iterations)
{
    double fixed_x, fixed_f;
    double x, fx, denominator, new_x;
    double elapsed;
    int iterations = 0;
    int current_limit = max_iterations;
    int unlimited = 0;
    int interrupted = 0;
    int failed = 0;
    int choice;
    clock_t start_time = clock();

    if (math_function(a) == 0.0)
        x = a;
    else if (math_function(b) == 0.0)
        x = b;
    else
    {
        if ((math_function(a) > 0.0 && second_derivative_function(a) > 0.0) ||
            (math_function(a) < 0.0 && second_derivative_function(a) < 0.0))
        {
            fixed_x = a;
            x = b;
        }
        else
        {
            fixed_x = b;
            x = a;
        }

        fixed_f = math_function(fixed_x);

        while (1)
        {
            fx = math_function(x);

            if (fx == 0.0)
                break;

            denominator = fx - fixed_f;
            if (denominator == 0.0 || !isfinite(denominator))
            {
                printf("Error: chord formula cannot be evaluated.\n");
                failed = 1;
                break;
            }

            new_x = x - fx * (x - fixed_x) / denominator;
            iterations++;

            if (!isfinite(new_x) || new_x == x)
            {
                printf("The method cannot improve the approximation further.\n");
                failed = 1;
                break;
            }

            if (fabs(new_x - x) <= epsilon)
            {
                x = new_x;
                break;
            }

            x = new_x;

            if (!unlimited && iterations >= current_limit)
            {
                choice = continue_calculation(iterations, max_iterations);

                if (choice == 1)
                    current_limit += max_iterations;
                else if (choice == 2)
                    unlimited = 1;
                else
                {
                    interrupted = 1;
                    break;
                }
            }
        }
    }

    elapsed = (double)(clock() - start_time) / CLOCKS_PER_SEC;

    printf("\n--- Chord method ---\n");
    if (interrupted)
        printf("Calculation stopped by the user. Intermediate result:\n");
    printf("Root x = %.12lf\n", x);
    printf("f(x) = %.12lf\n", math_function(x));
    printf("Iterations = %d\n", iterations);
    printf("Time = %.6lf seconds\n", elapsed);

    if (interrupted || failed)
        return NAN;

    return x;
}
