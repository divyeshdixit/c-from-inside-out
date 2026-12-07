/* DEFECTIVE canteen_v7_buggy.c — Four Planted Defects */
#include <stdio.h>
#include "canteen_io.h"

int main(void)
{
    int orders_served = 0;
    int daily_revenue = 0;

    int more = read_int("Take order? (1=Yes, 0=Close): ");
    while (more == 1) {
        orders_served = orders_served + 1;
        int subtotal = read_int("Order subtotal (paise): ");

        int discount = 0;
        if (subtotal > 10000) {                 /* Bug 1: Boundary off-by-one (> vs >=) */
            discount = (subtotal * 10) / 100;
        }

        int payable = subtotal + discount;      /* Bug 2: Adds discount instead of subtracting! */
        daily_revenue = payable;                /* Bug 3: Overwrites instead of accumulating! */

        printf("Order #%d Payable: Rs %d.%02d\n",
               orders_served, payable / 100, payable % 100);
        more = read_int("Another order? (1=Yes, 0=Close): ");
    }

    int avg = daily_revenue / orders_served;    /* Bug 4: Divide-by-zero crash on 0 orders! */
    printf("Average Bill: Rs %d.%02d\n", avg / 100, avg % 100);
    return 0;
}
