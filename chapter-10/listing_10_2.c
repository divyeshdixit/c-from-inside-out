#include <stdio.h>

int main(void)
{
    int price = 1500;
    int *p = &price;

    printf("Before: price = %d, *p = %d\n", price, *p);
    *p = 1800;   /* Follow p to 0x1004 and store 1800 there */
    printf("After:  price = %d, *p = %d\n", price, *p);
    return 0;
}
