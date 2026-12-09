/* canteen_v9.c - Milestone 9: Multi-Product Prices & Live Stock Tracker */
#include <stdio.h>
#include <assert.h>
#include "canteen_io.h"

#define MENU_COUNT 4

void print_rupees(int paise)
{
    printf("Rs %4d.%02d", paise / 100, paise % 100);
}

int main(void)
{
    /* Item codes: 0=Chai, 1=Samosa, 2=Vada Pav, 3=Masala Dosa */
    int prices_paise[MENU_COUNT] = { 1250, 1500, 2500, 3500 };
    int stock[MENU_COUNT]        = {   30,   20,   15,   10 };
    int daily_revenue            = 0;

    printf("=============================================\n");
    printf("   MULTI-PRODUCT CANTEEN INVENTORY v9.0      \n");
    printf("=============================================\n");

    int active = 1;
    while (active == 1) {
        printf("\nMenu: [0] Chai  [1] Samosa  [2] Vada Pav  [3] Dosa\n");
        for (int i = 0; i < MENU_COUNT; i = i + 1) {
            printf("  Code %d -> Price: ", i);
            print_rupees(prices_paise[i]);
            printf("  | Stock: %2d\n", stock[i]);
        }

        int code = read_int("\nEnter item code (0-3, or -1 to close shop): ");
        if (code == -1) {
            active = 0;
        } else if (code < 0 || code >= MENU_COUNT) {
            printf("  Invalid code! Choose between 0 and %d.\n", MENU_COUNT - 1);
        } else {
            int qty = read_int("  Quantity ordered: ");
            if (qty <= 0) {
                printf("  Error: Quantity must be positive.\n");
            } else if (qty > stock[code]) {
                printf("  Sorry! Only %d units left for item #%d.\n",
                       stock[code], code);
            } else {
                int bill = prices_paise[code] * qty;
                stock[code] = stock[code] - qty;
                daily_revenue = daily_revenue + bill;
                assert(stock[code] >= 0);

                printf("  Billed: ");
                print_rupees(bill);
                printf("  (Remaining stock for #%d: %d)\n", code, stock[code]);
            }
        }
    }

    /* Closing-Time Audit: Linear Search (lowest stock) + Aggregation (shelf value) */
    int lowest_idx      = 0;
    int total_shelf_val = 0;
    for (int i = 0; i < MENU_COUNT; i = i + 1) {
        total_shelf_val = total_shelf_val + (prices_paise[i] * stock[i]);
        if (stock[i] < stock[lowest_idx]) {
            lowest_idx = i;
        }
    }

    printf("\n============ END-OF-DAY AUDIT =============\n");
    printf("Daily Revenue        : "); print_rupees(daily_revenue);   printf("\n");
    printf("Remaining Shelf Value: "); print_rupees(total_shelf_val); printf("\n");
    printf("Lowest Stock Item    : Code #%d (%d units left)\n",
           lowest_idx, stock[lowest_idx]);
    printf("===========================================\n");
    return 0;
}
