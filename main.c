/* ДЗ к лаб. 17, задание 3, вариант 4: влияние выбора шага на скорость сортировки Шелла */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

int *full_array(int *ptrarr, int n)
{
    for (int i = 0; i < n; i++)
        ptrarr[i] = rand() % 100000;
    return ptrarr;
}

#define MAX_GAPS 1024

static int cmp_int(const void *a, const void *b)
{
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int gaps_shell(int n, int *gaps)
{
    int cnt = 0;
    for (int d = n / 2; d >= 1; d /= 2)
        gaps[cnt++] = d;
    for (int i = 0; i < cnt / 2; i++) {       /* разворот: по возрастанию */
        int t = gaps[i];
        gaps[i] = gaps[cnt - 1 - i];
        gaps[cnt - 1 - i] = t;
    }
    return cnt;
}

int gaps_hibbard(int n, int *gaps)
{
    int cnt = 0;
    for (long long d = 1; d < n; d = d * 2 + 1)
        gaps[cnt++] = (int)d;
    return cnt;
}

int gaps_sedgewick(int n, int *gaps)
{
    int cnt = 0;
    for (int k = 0; ; k++) {
        long long d;
        if (k % 2 == 0)
            d = 9LL * (1LL << k) - 9LL * (1LL << (k / 2)) + 1;
        else
            d = 8LL * (1LL << k) - 6LL * (1LL << ((k + 1) / 2)) + 1;
        if (d >= n) break;
        gaps[cnt++] = (int)d;
    }
    return cnt;
}

int gaps_pratt(int n, int *gaps)
{
    int cnt = 0;
    for (long long p = 1; p < n; p *= 2)
        for (long long d = p; d < n; d *= 3)
            gaps[cnt++] = (int)d;
    qsort(gaps, cnt, sizeof(int), cmp_int);
    return cnt;
}

int gaps_ciura(int n, int *gaps)
{
    static const int base[] = {1, 4, 10, 23, 57, 132, 301, 701, 1750};
    int cnt = 0;
    long long d = 0;
    for (int i = 0; i < 9; i++) {
        if (base[i] >= n) return cnt;
        gaps[cnt++] = base[i];
        d = base[i];
    }
    for (;;) {                                /* продолжение: d = 2.25 * d */
        d = d * 9 / 4;
        if (d >= n) break;
        gaps[cnt++] = (int)d;
    }
    return cnt;
}

int gaps_fibonacci(int n, int *gaps)
{
    int cnt = 0;
    long long a = 1, b = 2;
    while (a < n) {
        gaps[cnt++] = (int)a;
        long long c = a + b;
        a = b;
        b = c;
    }
    return cnt;
}

long long sort_shell(int *ptrarr, int n, const int *gaps, int cnt)
{
    long long cmp = 0;
    for (int g = cnt - 1; g >= 0; g--) {      /* от большего шага к меньшему */
        int d = gaps[g];
        for (int i = d; i < n; i++) {
            int temp = ptrarr[i];
            int j = i;
            while (j >= d) {
                cmp++;
                if (ptrarr[j - d] > temp) {
                    ptrarr[j] = ptrarr[j - d];
                    j -= d;
                } else break;
            }
            ptrarr[j] = temp;
        }
    }
    return cmp;
}

/* ДЗ к лаб. 17, задание 3, вариант 4:
 * оценка влияния выбора шага на скорость сортировки Шелла
 * для фиксированного размера выборки. */

#ifdef _WIN32
#include <windows.h>
static double now_sec(void)
{
    LARGE_INTEGER f, c;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart / (double)f.QuadPart;
}
#else
static double now_sec(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}
#endif

typedef int (*gaps_fn)(int, int *);

static int is_sorted(const int *a, int n)
{
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i]) return 0;
    return 1;
}

static void print_pad(const char *s, int width)   /* выравнивание с учётом UTF-8 */
{
    int len = 0;
    for (const char *p = s; *p; p++)
        if (((unsigned char)*p & 0xC0) != 0x80) len++;
    printf("%s", s);
    for (int i = len; i < width; i++) putchar(' ');
}

int main(void)
{
    static const char *names[6] = {"Шелла (N/2)", "Хиббарда", "Седжвика", "Пратта", "Циура", "Фибоначчи"};
    static const gaps_fn funcs[6] = {gaps_shell, gaps_hibbard, gaps_sedgewick, gaps_pratt, gaps_ciura, gaps_fibonacci};
    const int RUNS = 20;
    double tm[6];
    long long cmp[6];
    int ngaps[6];
    int errors = 0;
    int gaps[MAX_GAPS];
    int n;

    printf("Введите размер массива (например, 100000): ");
    if (scanf("%d", &n) != 1 || n < 10) {
        printf("Некорректный размер\n");
        return 1;
    }

    int *src = (int *)malloc(n * sizeof(int));
    int *work = (int *)malloc(n * sizeof(int));
    if (!src || !work) {
        printf("Ошибка выделения памяти\n");
        free(src); free(work);
        return 1;
    }

    for (int q = 0; q < 6; q++) {
        int cnt = funcs[q](n, gaps);
        double sum = 0.0;
        long long csum = 0;
        srand(12345);                       /* одни и те же данные для всех последовательностей */
        for (int r = 0; r < RUNS; r++) {
            full_array(src, n);
            memcpy(work, src, n * sizeof(int));
            double t0 = now_sec();
            csum += sort_shell(work, n, gaps, cnt);
            sum += now_sec() - t0;
            if (!is_sorted(work, n)) errors++;
        }
        tm[q] = sum / RUNS;
        cmp[q] = csum / RUNS;
        ngaps[q] = cnt;
    }
    free(src);
    free(work);

    double best = tm[0];
    for (int q = 1; q < 6; q++)
        if (tm[q] < best) best = tm[q];

    FILE *csv = fopen("shell_results.csv", "w");
    if (csv) fprintf(csv, "Последовательность;Размер;Число шагов;Время (с);Сравнений;Относительная скорость\n");

    printf("\nСортировка Шелла, N = %d, случайные данные, %d запусков\n\n", n, RUNS);
    print_pad("Последовательность", 20); print_pad("Шагов", 7);
    print_pad("Время (с)", 12); print_pad("Сравнений", 14); printf("Относительная скорость\n");
    for (int q = 0; q < 6; q++) {
        double rel = (tm[q] > 0) ? best / tm[q] : 1.0;
        print_pad(names[q], 20);
        printf("%-7d%-12.6f%-14lld%.2f\n", ngaps[q], tm[q], cmp[q], rel);
        if (csv) fprintf(csv, "%s;%d;%d;%.6f;%lld;%.2f\n", names[q], n, ngaps[q], tm[q], cmp[q], rel);
    }
    if (csv) fclose(csv);
    printf("\nОтносительная скорость = время самой быстрой последовательности / время данной.\n");
    if (errors) printf("ВНИМАНИЕ: неотсортированных результатов: %d\n", errors);
    else printf("Проверка: все массивы отсортированы корректно. Таблица сохранена в shell_results.csv\n");
    return 0;
}
