/* canteen_v2.c — Milestone 2: Remembering Item Price and Quantity */
#include <stdio.h>

int main(void)
{
    int item_price_rupees = 15;
    int quantity_ordered = 2;

    printf("=== College Canteen Billing System ===\n");
    printf("Initial order -> Price: Rs %d, Quantity: %d\n",
           item_price_rupees, quantity_ordered);

    /* Customer says: "Actually, add one more samosa please!" */
    quantity_ordered = quantity_ordered + 1;

    printf("Updated order -> Price: Rs %d, Quantity: %d\n",
           item_price_rupees, quantity_ordered);

    return 0;
}
