/* canteen_v6.c - Milestone 6: Accept and Total Multiple Orders */
#include <stdio.h>
#include "canteen_io.h"

int main(void)
{
    printf("============================================\n");
    printf("   CANTEEN MULTI-ORDER BILLING SYSTEM v6.0  \n");
    printf("============================================\n");

    int total_orders  = 0;
    int daily_revenue = 0;
    int largest_bill  = 0;

    int more_orders = read_int("Start a customer order? (1=Yes, 0=Close Shop): ");

    while (more_orders == 1) {
        total_orders = total_orders + 1;
        printf("\n--- Order #%d ---\n", total_orders);

        int order_total = 0;
        int item_price  = read_int("  Item price in paise (0 to finish order): ");

        while (item_price > 0) {
            order_total = order_total + item_price;
            item_price  = read_int("  Next item price in paise (0 to finish):  ");
        }

        int discount = 0;
        if (order_total >= 10000) {
            discount = (order_total * 10) / 100;
        }
        int payable = order_total - discount;

        printf("  Order #%d Payable: Rs %d.%02d (Discount: Rs %d.%02d)\n",
               total_orders, payable / 100, payable % 100,
               discount / 100, discount % 100);

        daily_revenue = daily_revenue + payable;
        if (payable > largest_bill) {
            largest_bill = payable;
        }

        more_orders = read_int("\nTake another order? (1=Yes, 0=Close Shop): ");
    }

    printf("\n=========== END-OF-DAY SUMMARY ===========\n");
    printf("Total Orders Served : %d\n", total_orders);
    printf("Total Daily Revenue : Rs %4d.%02d\n",
           daily_revenue / 100, daily_revenue % 100);
    printf("Largest Single Bill : Rs %4d.%02d\n",
           largest_bill / 100, largest_bill % 100);
    printf("==========================================\n");
    return 0;
}
