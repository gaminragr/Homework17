#include <stdlib.h>
#include "shell.h"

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
