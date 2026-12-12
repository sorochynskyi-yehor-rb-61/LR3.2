#include <stdio.h>
#include <math.h>
#include "funcs.h"

/*
Математичний рівень:
Розв'язання нелінійного рівняння f(x) = 0 методами
половинного ділення та хорд.

Алгоритмічний рівень:
Вибрати метод, ввести проміжок ізоляції, точність та ліміт
ітерацій, перевірити початкові умови й виконати обчислення.

Програмний рівень:
Головна функція main() використовує змінні типів double та int,
функції scanf() і printf(), оператори if та викликає функції
з файлу funcs.c.
*/
int main(void)
{
    double a, b, epsilon, root;
    int method, max_iterations;

    printf("NONLINEAR EQUATION SOLVER (VARIANT 17)\n");
    printf("f(x) = (x + 125)^3 - 45*x - 18\n\n");

    printf("Choose method:\n");
    printf("1 - Bisection method\n");
    printf("2 - Chord method\n");
    printf("3 - Compare both methods\n");
    printf("Your choice: ");

    if (scanf("%d", &method) != 1 || method < 1 || method > 3)
    {
        printf("Error: invalid method.\n");
        return 1;
    }

    printf("Enter left boundary a: ");
    if (scanf("%lf", &a) != 1 || !isfinite(a))
    {
        printf("Error: invalid left boundary.\n");
        return 1;
    }

    printf("Enter right boundary b: ");
    if (scanf("%lf", &b) != 1 || !isfinite(b) || a >= b)
    {
        printf("Error: the interval must satisfy a < b.\n");
        return 1;
    }

    if (!check_isolation_interval(a, b))
        return 1;

    printf("\nEnter calculation accuracy epsilon: ");
    if (scanf("%lf", &epsilon) != 1 || !isfinite(epsilon) || epsilon <= 0.0)
    {
        printf("Error: epsilon must be positive.\n");
        return 1;
    }

    printf("Enter maximum number of iterations in one block: ");
    if (scanf("%d", &max_iterations) != 1 || max_iterations < 1)
    {
        printf("Error: iteration limit must be positive.\n");
        return 1;
    }

    if (method == 1 || method == 3)
    {
        root = bisection_method(a, b, epsilon, max_iterations);
        if (isnan(root))
            return 0;
    }

    if (method == 2 || method == 3)
    {
        if (check_chord_conditions(a, b))
        {
            root = chord_method(a, b, epsilon, max_iterations);
            if (isnan(root))
                return 0;
        }
        else if (method == 2)
        {
            printf("The chord method cannot be used on this interval.\n");
            return 1;
        }
        else
        {
            printf("The chord method was skipped because its conditions are not satisfied.\n");
        }
    }

    return 0;
}
