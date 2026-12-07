#include <stdio.h>

int main(void)
{
    int samosa_paise = 1500
    int qty = 3;
    int total = samosa_paise * qty;

    printf("Total: Rs %d.%02d\n", total / 100, total % 100);
    return 0;
}
