#include <stdio.h>

int main(void)
{
    int prices_paise[4] = { 1250, 1500, 2500, 3500 };

    printf("First item price:  Rs %d.%02d\n",
           prices_paise[0] / 100, prices_paise[0] % 100);
    printf("Fourth item price: Rs %d.%02d\n",
           prices_paise[3] / 100, prices_paise[3] % 100);

    /* Updating a single slot works just like any ordinary variable */
    prices_paise[1] = 1800;   /* Samosa price changes from Rs 15.00 to Rs 18.00 */
    printf("Updated Samosa:    Rs %d.%02d\n",
           prices_paise[1] / 100, prices_paise[1] % 100);
    return 0;
}
