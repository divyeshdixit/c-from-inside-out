/* KABIR'S COPY-PASTE ATTEMPT - 10 ALMOST-IDENTICAL STATEMENTS */
#include <stdio.h>
#include "canteen_io.h"

int main(void)
{
    int total_paise = 0;

    total_paise = total_paise + read_int("Item 1 price (paise): ");
    total_paise = total_paise + read_int("Item 2 price (paise): ");
    total_paise = total_paise + read_int("Item 3 price (paise): ");
    total_paise = total_paise + read_int("Item 4 price (paise): ");
    total_paise = total_paise + read_int("Item 5 price (paise): ");
    total_paise = total_paise + read_int("Item 6 price (paise): ");
    total_paise = total_paise + read_int("Item 7 price (paise): ");
    total_paise = total_paise + read_int("Item 8 price (paise): ");
    total_paise = total_paise + read_int("Item 9 price (paise): ");
    total_paise = total_paise + read_int("Item 10 price (paise): ");

    printf("Grand Total: Rs %d.%02d\n", total_paise / 100, total_paise % 100);
    return 0;
}
