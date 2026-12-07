/* KABIR'S DEFECTIVE POINTER PROGRAM — Spot All Three Defects */
#include <stdio.h>

int main(void)
{
    int samosa_paise = 1500;
    int *selected;                        /* Defect 1: Uninitialized pointer! */

    selected = samosa_paise;              /* Defect 2: Missing & (int -> int *) */
    *selected = *selected + 200;

    int *other = NULL;
    printf("Other: %d\n", *other);        /* Defect 3: Dereferencing NULL! */
    printf("Updated samosa: Rs %d.%02d\n",
           samosa_paise / 100, samosa_paise % 100);
    return 0;
}
