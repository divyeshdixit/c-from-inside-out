/* KABIR'S DEFECTIVE LOOP PROGRAM */
#include <stdio.h>
#include "canteen_io.h"

int main(void)
{
    int total_paise;                                /* Defect 1: Uninitialized! */
    int big_orders = 0;

    for (int i = 0; i <= 4; i = i + 1); {           /* Defect 2 & 3: <= 4 and ; */
        int bill = read_int("Order total (paise): ");
        total_paise = total_paise + bill;
        if (bill >= 1500) {
            big_orders = big_orders + 1;
        }
    }

    printf("Total: Rs %d.%02d, Big orders: %d\n",
           total_paise / 100, total_paise % 100, big_orders);
    return 0;
}
