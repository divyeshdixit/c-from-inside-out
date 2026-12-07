#include <stdio.h>

void swap(int *a, int *b)
{
    if (a == NULL || b == NULL) {
        return;                 /* Safety guard against NULL pointers */
    }
    int temp = *a;              /* Read value at address a (1250) */
    *a = *b;                    /* Write value at address b (1500) into address a */
    *b = temp;                  /* Write saved temp (1250) into address b */
}

int main(void)
{
    int chai   = 1250;
    int samosa = 1500;

    printf("Before: chai = %d, samosa = %d\n", chai, samosa);
    swap(&chai, &samosa);       /* Pass addresses across the function boundary */
    printf("After:  chai = %d, samosa = %d\n", chai, samosa);
    return 0;
}
