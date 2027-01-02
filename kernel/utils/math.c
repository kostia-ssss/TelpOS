#include "math.h"

int telpos_abs(int n) 
{
    if (n >= 0) return n;
    else return -n;
}

int telpos_min(int a, int b)
{
    if (a <= b) return a;
    else return b;
}

int telpos_max(int a, int b)
{
    if (a >= b) return a;
    else return b;
}

int telpos_clamp(int min, int max, int n)
{
    if (n >= min && n <= max) return n;
    if (n < min) return min;
    if (n > max) return max;
}

int telpos_sign(int n)
{
    if (n < 0) return -1;
    if (n == 0) return 0;
    if (n > 0) return 1;
}