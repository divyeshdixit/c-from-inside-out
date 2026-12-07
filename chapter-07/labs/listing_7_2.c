#include <stdio.h>
#include "canteen_io.h"

int main(void)
{
    int daily_total = 45000;
    int orders_served = read_int("How many orders were served today? ");

    int average_paise = daily_total / orders_served;
    printf("Average bill: Rs %d.%02d\n",
           average_paise / 100, average_paise % 100);
    return 0;
}
