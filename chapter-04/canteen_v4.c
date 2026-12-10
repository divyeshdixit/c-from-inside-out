/* canteen_v4.c - Milestone 4: Interactive Canteen Billing Calculator */
#include <stdio.h>
#include "canteen_io.h"

int main(void)
{
    printf("========================================\n");
    printf("   INTERACTIVE CANTEEN BILLING v4.0     \n");
    printf("========================================\n");

    int chai_paise   = read_int("Chai price (in paise, e.g. 1250):   ");
    int chai_qty     = read_int("Chai quantity ordered:              ");
    int samosa_paise = read_int("Samosa price (in paise, e.g. 1500): ");
    int samosa_qty   = read_int("Samosa quantity ordered:            ");
    int friends      = read_int("Split bill among how many friends?: ");

    int chai_total   = chai_paise * chai_qty;
    int samosa_total = samosa_paise * samosa_qty;
    int grand_total  = chai_total + samosa_total;

    int per_friend   = grand_total / friends;
    int leftover     = grand_total % friends;

    printf("\n----------- ITEMIZED RECEIPT -----------\n");
    printf("Chai   (%2d) : Rs %4d.%02d\n",
           chai_qty, chai_total / 100, chai_total % 100);
    printf("Samosa (%2d) : Rs %4d.%02d\n",
           samosa_qty, samosa_total / 100, samosa_total % 100);
    printf("----------------------------------------\n");
    printf("GRAND TOTAL : Rs %4d.%02d\n", grand_total / 100, grand_total % 100);
    printf("Each pays   : Rs %4d.%02d  (Leftover: %d paise)\n",
           per_friend / 100, per_friend % 100, leftover);
    printf("========================================\n");
    return 0;
}
