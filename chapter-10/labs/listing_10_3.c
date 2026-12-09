/* KABIR'S DEFECTIVE POINTER PROGRAM - Spot All Three Defects */
#include <stdio.h>

int main(void)
{
    int samosa_paise = 1500;
    int *selected;

    selected = samosa_paise;
    *selected = *selected + 200;

    int *other = NULL;
    printf("Other: %d\n", *other);
    printf("Updated samosa: Rs %d.%02d\n",
           samosa_paise / 100, samosa_paise % 100);
    return 0;
}
