/* canteen_v7.c - Milestone 7: Diagnosed, Repaired, and Assertion-Verified */
#include <stdio.h>
#include <assert.h>
#include "canteen_io.h"

int main(void)
{
    printf("============================================\n");
    printf("   CANTEEN BILLING SYSTEM v7.0 (VERIFIED)   \n");
    printf("============================================\n");

    int orders_served = 0;
    int daily_revenue = 0;

    int more = read_int("Take order? (1=Yes, 0=Close): ");
    while (more == 1) {
        int subtotal = read_int("Order subtotal (paise): ");
        if (subtotal <= 0) {
            printf("  Ignored: subtotal must be positive.\n");
        } else {
            orders_served = orders_served + 1;
            int discount = 0;
            if (subtotal >= 10000) {
                discount = subtotal / 10;   /* 10% off; dividing cannot overflow */
            }

            int payable = subtotal - discount;
            assert(payable > 0 && payable <= subtotal);

            daily_revenue = daily_revenue + payable;
            printf("  Order #%d Payable: Rs %d.%02d (Saved Rs %d.%02d)\n",
                   orders_served, payable / 100, payable % 100,
                   discount / 100, discount % 100);
        }
        more = read_int("Another order? (1=Yes, 0=Close): ");
    }

    printf("\n=========== VERIFIED SHIFT REPORT ==========\n");
    printf("Orders Served : %d\n", orders_served);
    printf("Daily Revenue : Rs %4d.%02d\n", daily_revenue / 100, daily_revenue % 100);
    if (orders_served > 0) {
        int avg = daily_revenue / orders_served;
        assert(avg >= 0);
        printf("Average Bill  : Rs %4d.%02d\n", avg / 100, avg % 100);
    } else {
        printf("Average Bill  : N/A (No orders served)\n");
    }
    printf("============================================\n");
    return 0;
}
