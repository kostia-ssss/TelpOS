#include "conversion.h"

char *telpos_int_to_str(int n, char *result)
{
    int negative = 0;
    int i = 0;

    if (n < 0)
    {
        negative = 1;
        n = -n;
    }

    do
    {
        int last = n % 10;
        n /= 10;

        result[i++] = '0' + last;
    }
    while (n > 0);

    if (negative)
        result[i++] = '-';

    result[i] = '\0';

    int left = 0;
    int right = i - 1;

    while (left < right)
    {
        char temp = result[left];
        result[left] = result[right];
        result[right] = temp;

        left++;
        right--;
    }

    return result;
}

char *telpos_uintn_to_str(UINTN n, char *result)
{
    int i = 0;

    do
    {
        unsigned int last = n % 10;
        n /= 10;

        result[i++] = '0' + last;
    }
    while (n > 0);

    result[i] = '\0';

    int left = 0;
    int right = i - 1;

    while (left < right)
    {
        char temp = result[left];
        result[left] = result[right];
        result[right] = temp;

        left++;
        right--;
    }

    return result;
}