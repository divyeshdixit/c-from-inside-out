/* canteen_v5.c - Milestone 5: Input Validation & Tiered Discount Eligibility */
#include <stdio.h>
#include <stdbool.h>
#include "canteen_io.h"

int main(void)
{
    printf("==========================================\n");
    printf("   CANTEEN BILLING & DISCOUNTS v5.0       \n");
    printf("==========================================\n");

    int unit_paise = read_int("Unit price (in paise, e.g. 2500): ");
    int qty        = read_int("Quantity ordered:                 ");
    int has_id     = read_int("Student ID shown? (1=Yes, 0=No):  ");
    int friends    = read_int("Split bill among how many?:       ");

    /* Guard against invalid inputs before calculating or dividing */
    if (unit_paise <= 0 || qty <= 0 || friends <= 0) {
        printf("Error: Price, quantity, and friends must all be positive.\n");
        return 1;
    }

    int subtotal_paise = unit_paise * qty;
    int discount_paise = 0;
    bool is_student    = (has_id == 1);

    if (subtotal_paise >= 20000) {
        discount_paise = (subtotal_paise * 15) / 100;
        printf("\nApplied: 15%% Mega Order Discount!\n");
    } else if (subtotal_paise >= 10000 && is_student) {
        discount_paise = (subtotal_paise * 10) / 100;
        printf("\nApplied: 10%% Student ID Discount!\n");
    } else {
        printf("\nApplied: Standard Pricing (No Discount)\n");
    }

    int payable_paise  = subtotal_paise - discount_paise;
    int share_paise    = payable_paise / friends;
    int leftover_paise = payable_paise % friends;

    printf("------------------------------------------\n");
    printf("Subtotal    : Rs %4d.%02d\n", subtotal_paise / 100, subtotal_paise % 100);
    printf("Discount    : Rs %4d.%02d\n", discount_paise / 100, discount_paise % 100);
    printf("Net Payable : Rs %4d.%02d\n", payable_paise / 100,  payable_paise % 100);
    printf("Each pays   : Rs %4d.%02d (Leftover: %d paise)\n",
           share_paise / 100, share_paise % 100, leftover_paise);
    printf("==========================================\n");
    return 0;
}
