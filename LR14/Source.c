#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES
#include <locale.h>
#include <stdio.h>
#include <math.h>

#define N 100
#define EPS 1e-6

double* full_elements(double* ptr_array, int n);
int put_elements(double* ptr_array, int n);
double* calc_elements(double* ptr_array, int n); 

double sum_elements(double* ptr_array, int begin, int end);
int find_element(double* ptr_array, int n, double element);

int find_min_multiple(double* ptr_array, int n, double k);

double calc(double x);

int find_mid_index(double* ptr_array, int n, int type);

int main()
{
    setlocale(LC_ALL, "RUS");

    double array[N];
    int size;

    printf("введите размер массива: ");
    if (scanf("%d", &size) != 1 || size <= 0 || size > N)
    {
        printf("размер должен быть от 1 до %d\n", N);
        while (getchar() != '\n');
        return 1;
    }

    double* p1 = full_elements(array, size); 
    printf("\nисходный массив:\n");
    int cnt1 = put_elements(array, size);
    printf("напечатано элементов: %d\n", cnt1);

    double* p2 = calc_elements(array, size); 
    printf("\nмассив после обработки (смена знака):\n");
    int cnt2 = put_elements(array, size);
    printf("напечатано элементов: %d\n", cnt2);

    // задание 2.1
    int begin = 0, end = size - 1;
    double s = sum_elements(array, begin, end);
    printf("\nСумма элементов с %d по %d: %.4lf\n", begin, end, s);

    // задание 2.2
    double target;
    printf("\nВведите значение для поиска: ");
    scanf("%lf", &target);

    int idx = find_element(array, size, target);
    if (idx != -1)
    {
        printf("элемент найден, индекс: %d\n", idx);
    }
    else
    {
        printf("элемент не найден\n");
    }

    // задание 3, вариант 6?
    double k;
    printf("\nвведите k: ");
    scanf("%lf", &k);

    int pos = find_min_multiple(array, size, k);
    if (pos != -1)
    {
        printf("порядковый номер минимального элемента, кратного %.4lf: %d (значение %.4lf)\n\n\n",
            k, pos, array[pos - 1]);
    }

    else
    {
        printf("элементов, кратных %.4lf, не найдено\n\n\n", k);
    }


    // дз, вариант 18

    int type;
    printf("\nвведите тип элементов:\n");
    printf("1 - положительные\n");
    printf("2 - отрицательные\n");
    printf("3 - нулевые\n");
    printf("ваш выбор: ");
    scanf("%d", &type);

    int mid = find_mid_index(array, size, type);
    if (mid != -1)
    {
        printf("индекс элемента в середине интервала между первым и последним: %d (значение %.4lf)\n",
            mid, array[mid]);
    }
    else
    {
        printf("подходящих элементов не найдено (возвращено -1)\n");
    }

    return 0;
}

double* full_elements(double* ptr_array, int n)
{
    double x0 = 1.0, xk = 3.0;
    double h = (n > 1) ? (xk - x0) / (n - 1) : 0.0;

    for (int i = 0; i < n; i++)
    {
        double x = x0 + i * h;
        *(ptr_array + i) = calc(x);
    }
    return ptr_array;
}

int put_elements(double* ptr_array, int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("a[%d] = %10.4lf\n", i, *(ptr_array + i));
    }
    return n;
}

double* calc_elements(double* ptr_array, int n)
{
    for (int i = 0; i < n; i++)
    {
        *(ptr_array + i) = -*(ptr_array + i);
    }
    return ptr_array;
}

double sum_elements(double* ptr_array, int begin, int end)
{
    if (begin < 0) begin = 0;
    if (end < 0) return 0.0;
    if (begin > end) return 0.0;

    double sum = 0.0;
    for (int i = begin; i <= end; i++)
    {
        sum += *(ptr_array + i);
    }
    return sum;
}

int find_element(double* ptr_array, int n, double element)
{
    for (int i = 0; i < n; i++)
    {
        if (fabs(*(ptr_array + i) - element) < 1e-6)
        {
            return i;
        }
    }
    return -1;
}

int find_min_multiple(double* ptr_array, int n, double k)
{
    if (k == 0.0)
    {
        return -1;
    }

    int best_pos = -1;
    double best_val = 0.0;

    for (int i = 0; i < n; i++)
    {
        double v = *(ptr_array + i);

        if (fabs(fmod(v, k)) < EPS)
        {
            if (best_pos == -1 || v < best_val)
            {
                best_val = v;
                best_pos = i + 1;
            }
        }
    }
    return best_pos;
}

int find_mid_index(double* ptr_array, int n, int type)
{
    int first = -1;
    int last = -1;

    for (int i = 0; i < n; i++)
    {
        double v = *(ptr_array + i);
        int ok = 0;

        if (type == 1)
        {
            ok = (v > EPS);
        }

        else if (type == 2)
        {
            ok = (v < -EPS);
        }

        else if (type == 3)
        {
            ok = (fabs(v) < EPS);
        }

        if (ok)
        {
            if (first == -1) first = i;
            last = i;
        }
    }

    if (first == -1)
    {
        return -1;
    }

    return (first + last) / 2;
}

double calc(double x)
{
    double result = pow(x, 3) - 4 * pow(x, 2) + 2;
    return result;
}