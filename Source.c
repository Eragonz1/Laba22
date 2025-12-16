#include <locale.h>
#include <stdio.h>
#include <math.h>

typedef double (*TFun)(double);

double Y(double);
double V(double);
double S(double);
void t_rez(TFun, double, double, double);
void calculate_value(TFun f);
void calculate_range(TFun f, double a, double b);

int main()
{

    int main_choice, func_choice;
    double a, b, h;
    int menu;
    TFun selected_func;

    do {
        printf("\n---МЕНЮ---\n");
        printf("1. Вычислить значение функции\n");
        printf("2. Табулировать функцию\n");
        printf("3. Вычислить размах функции\n");
        printf("4. Выход\n");
        printf("Выберите действие: ");
        scanf("%d", &main_choice);

        if (main_choice == 4) break;

        if (main_choice >= 1 && main_choice <= 3) {
            printf("\nВыберите функцию:\n");
            printf("1. Y(x)\n");
            printf("2. V(x)\n");
            printf("3. S(x)\n");
            printf("Ваш выбор: ");
            scanf("%d", &func_choice);

            switch (func_choice) {
            case 1: selected_func = Y; break;
            case 2: selected_func = V; break;
            case 3: selected_func = S; break;
            default:
                printf("Неверный выбор функции!\n");
                continue;
            }

            switch (main_choice) {
            case 1:
                calculate_value(selected_func);
                break;

            case 2: 
                puts("Введите начало, конец, шаг:");
                scanf("%lf%lf%lf", &a, &b, &h);

                printf("\n");
                if (func_choice == 1) puts("\t Функция Y(x)");
                else if (func_choice == 2) puts("\t Функция V(x)");
                else puts("\t Функция S(x)");

                t_rez(selected_func, a, b, h);
                break;

            case 3:
                printf("Введите начало интервала: ");
                scanf("%lf", &a);
                printf("Введите конец интервала: ");
                scanf("%lf", &b);

                calculate_range(selected_func, a, b);
                break;
            }
        }

    } while (main_choice != 4);

    printf("Выход из программы...\n");
    return 0;
}

double Y(double x) {
    if (x <= 0) {
        printf("Ошибка: x должен быть > 0\n");
        return 0;
    }
    return log(fabs(sqrt(pow(x, 3))));
}

double V(double x) {

    if (x > 1) {
        double arg = pow(x, 2) - 1;
        if (cos(arg) == 0) {
            printf("Ошибка: tg не определен\n");
            return 0;
        }
        return sqrt(tan(arg));
    }
    else if (x > 0 && x <= 1) {
        return -2 * x;
    }
    else {
        return exp(cos(x));
    }
}

double S(double x) {

    if (x + 1 == 0) {
        printf("Ошибка: деление на 0\n");
        return 0;
    }

    double t = (x - 1) / (x + 1);
    double result = t;
    result += (1.0 / 3.0) * pow(t, 3);
    result += (1.0 / 5.0) * pow(t, 5);
    result += (1.0 / 7.0) * pow(t, 7);

    return result;
}

void t_rez(TFun f, double xn, double xk, double h)
{
    puts("================================");
    printf("   x          y\n");
    puts("================================");

    int count = 0;
    for (double x = xn; x <= xk + h / 2; x += h) {
        double y = f(x);
        printf(" x = %5.2lf, y = %8.4lf\n", x, y);
        count++;

        if (count > 50) {
            printf("...\n");
            break;
        }
    }
    puts("================================");
}

void calculate_value(TFun f) {
    double x;
    printf("Введите значение x: ");
    scanf("%lf", &x);

    double result = f(x);
    printf("f(%.2lf) = %.4lf\n", x, result);
}

void calculate_range(TFun f, double a, double b) {
    double min_val, max_val;
    double x, y;

    x = a;
    y = f(x);
    min_val = y;
    max_val = y;

    double step = (b - a) / 100.0;
    if (step <= 0) step = 0.1;

    for (x = a; x <= b; x += step) {
        y = f(x);
        if (y < min_val) min_val = y;
        if (y > max_val) max_val = y;
    }

    y = f(b);
    if (y < min_val) min_val = y;
    if (y > max_val) max_val = y;

    printf("\n---Результаты---\n");
    printf("Интервал по X: [%.2lf, %.2lf]\n", a, b);
    printf("Минимальное значение Y: %.4lf\n", min_val);
    printf("Максимальное значение Y: %.4lf\n", max_val);
    printf("Размах по оси Y: %.4lf\n", max_val - min_val);
    printf("Размах по оси X: %.4lf\n\n", b - a);
}
