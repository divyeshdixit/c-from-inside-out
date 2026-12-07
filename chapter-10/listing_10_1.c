#include <stdio.h>

int main(void)
{
    int price = 1500;
    int *p = &price;

    printf("Value of price   : %d\n", price);
    printf("Address of price : %p\n", (void *)&price);
    printf("Value stored in p: %p\n", (void *)p);
    printf("Address of p     : %p\n", (void *)&p);
    return 0;
}
