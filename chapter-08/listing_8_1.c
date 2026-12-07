#include <stdio.h>

/* Function 1: Receives price and qty, returns subtotal in paise */
int calc_subtotal(int unit_paise, int qty)
{
    return unit_paise * qty;
}

/* Function 2: Receives paise, prints formatted rupees, returns nothing (void) */
void print_rupees(int paise)
{
    printf("Rs %d.%02d", paise / 100, paise % 100);
}

int main(void)
{
    int sub = calc_subtotal(1500, 3);   /* Function call with arguments 1500, 3 */
    printf("Subtotal: ");
    print_rupees(sub);                  /* Calling a void function */
    printf("\n");
    return 0;
}
