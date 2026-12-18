#ifndef SHELL_H
#define SHELL_H

#define MAX_GAPS 1024

/* Последовательности шагов. Каждая функция заполняет gaps по ВОЗРАСТАНИЮ
 * (все шаги < n, последний элемент - наибольший шаг) и возвращает их число. */
int gaps_shell(int n, int *gaps);     /* N/2, N/4, ..., 1 */
int gaps_hibbard(int n, int *gaps);   /* 2^k - 1: 1, 3, 7, 15, ... */
int gaps_sedgewick(int n, int *gaps); /* 1, 5, 19, 41, 109, 209, ... */
int gaps_pratt(int n, int *gaps);     /* 2^p * 3^q: 1, 2, 3, 4, 6, 8, 9, ... */
int gaps_ciura(int n, int *gaps);     /* 1, 4, 10, 23, 57, 132, 301, 701, 1750, ... */
int gaps_fibonacci(int n, int *gaps); /* 1, 2, 3, 5, 8, 13, ... */

/* Сортировка Шелла с заданными шагами (gaps по возрастанию, cnt штук).
 * Возвращает число сравнений элементов. */
long long sort_shell(int *ptrarr, int n, const int *gaps, int cnt);

#endif
