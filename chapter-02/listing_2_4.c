#include <stdio.h>

int main(void)
{
    int tea_price = 10;
    int qty = 2;
    int extra = 1;

    qty = qty + extra;
    extra = 4;
    tea_price = 12;

    printf("Price: %d, Quantity: %d, Extra: %d\n", tea_price, qty, extra);
    return 0;
}
