/* canteen_v8.c — Milestone 8: Modular Functions for Price, Discount & Bill Printing */
#include <stdio.h>
#include <assert.h>
#include "canteen_io.h"

/* Function Prototypes (Contracts) */
int  calc_subtotal(int unit_paise, int qty);
int  calc_discount(int subtotal_paise, int has_id);
void print_rupees(int paise);
void print_receipt(int order_num, int subtotal, int discount, int payable);

int main(void)
{
    printf("============================================\n");
    printf("   MODULAR CANTEEN BILLING SYSTEM v8.0      \n");
    printf("============================================\n");

    int orders_served = 0;
    int daily_revenue = 0;
    int more = read_int("Start customer order? (1=Yes, 0=Close): ");

    while (more == 1) {
        int unit_paise = read_int("  Item price in paise (e.g., 3000): ");
        int qty        = read_int("  Quantity ordered:                 ");
        int has_id     = read_int("  Student ID shown? (1=Yes, 0=No):  ");

        if (unit_paise <= 0 || qty <= 0) {
            printf("  Error: Price and quantity must be positive.\n");
        } else {
            orders_served = orders_served + 1;

            int subtotal = calc_subtotal(unit_paise, qty);
            int discount = calc_discount(subtotal, has_id);
            int payable  = subtotal - discount;
            assert(payable > 0 && payable <= subtotal);

            print_receipt(orders_served, subtotal, discount, payable);
            daily_revenue = daily_revenue + payable;
        }

        more = read_int("\nTake another order? (1=Yes, 0=Close): ");
    }

    printf("\n=========== END-OF-DAY SUMMARY ===========\n");
    printf("Total Orders Served : %d\n", orders_served);
    printf("Total Daily Revenue : ");
    print_rupees(daily_revenue);
    printf("\n==========================================\n");
    return 0;
}

/* Function Definitions */
int calc_subtotal(int unit_paise, int qty)
{
    return unit_paise * qty;
}

int calc_discount(int subtotal_paise, int has_id)
{
    if (subtotal_paise >= 20000) {
        return (subtotal_paise * 15) / 100;     /* 15% Mega Discount */
    }
    if (subtotal_paise >= 10000 && has_id == 1) {
        return (subtotal_paise * 10) / 100;     /* 10% Student Discount */
    }
    return 0;
}

void print_rupees(int paise)
{
    printf("Rs %4d.%02d", paise / 100, paise % 100);
}

void print_receipt(int order_num, int subtotal, int discount, int payable)
{
    printf("\n--- Receipt #%d ---\n", order_num);
    printf("  Subtotal : "); print_rupees(subtotal); printf("\n");
    printf("  Discount : "); print_rupees(discount); printf("\n");
    printf("  Payable  : "); print_rupees(payable);  printf("\n");
    printf("------------------\n");
}
