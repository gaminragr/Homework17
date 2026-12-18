#include <stdlib.h>
#include "arrays.h"

int *full_array(int *ptrarr, int n)
{
    for (int i = 0; i < n; i++)
        ptrarr[i] = rand() % 100000;
    return ptrarr;
}
