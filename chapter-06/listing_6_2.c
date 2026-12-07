#include <stdio.h>
#include "canteen_io.h"

int main(void)
{
    int item_count  = read_int("How many items in this order? ");
    int total_paise = 0;
    int i           = 1;            /* 1. Initialize loop counter */

    while (i <= item_count) {       /* 2. Test condition before each pass */
        int price_paise = read_int("Enter item price (paise): ");
        total_paise = total_paise + price_paise;
        i = i + 1;                  /* 3. Update state toward exit */
    }

    printf("Grand Total: Rs %d.%02d\n", total_paise / 100, total_paise % 100);
    return 0;
}
