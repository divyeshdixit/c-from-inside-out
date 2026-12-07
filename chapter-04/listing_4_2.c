#include <stdio.h>
#include "canteen_io.h"

int main(void)
{
    int unit_paise = read_int("Enter item price in paise (e.g., 1500): ");
    int quantity   = read_int("Enter quantity ordered: ");

    int total_paise = unit_paise * quantity;
    printf("Total to collect: Rs %d.%02d\n",
           total_paise / 100, total_paise % 100);
    return 0;
}
