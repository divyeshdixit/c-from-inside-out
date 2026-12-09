/* canteen_v10.c - Milestone 10: Pointer-Driven Live Price-Board Updater */
#include <stdio.h>
#include "canteen_io.h"

void print_rupees(int paise)
{
    printf("Rs %d.%02d", paise / 100, paise % 100);
}

int main(void)
{
    int chai_paise   = 1250;
    int samosa_paise = 1500;
    int dosa_paise   = 3500;

    /* Pointer starts safely pointing nowhere */
    int *selected_price = NULL;

    printf("=============================================\n");
    printf("   CANTEEN LIVE PRICE-BOARD UPDATER v10.0    \n");
    printf("=============================================\n");

    int choice = read_int("Select item to update (1=Chai, 2=Samosa, 3=Dosa): ");

    if (choice == 1) {
        selected_price = &chai_paise;
    } else if (choice == 2) {
        selected_price = &samosa_paise;
    } else if (choice == 3) {
        selected_price = &dosa_paise;
    } else {
        printf("Unknown item code: no target selected.\n");
    }

    /* Safe NULL check before any dereference */
    if (selected_price != NULL) {
        printf("\nPointer selected_price holds address: %p\n", (void *)selected_price);
        printf("Current price at that address       : ");
        print_rupees(*selected_price);
        printf("\n");

        int new_paise = read_int("Enter new price in paise (e.g., 1800): ");
        if (new_paise > 0) {
            *selected_price = new_paise;   /* Indirectly updates the chosen variable! */
            printf("Updated indirectly via *selected_price!\n");
        } else {
            printf("Ignored: price must be positive.\n");
        }
    }

    printf("\n----------- CURRENT MENU BOARD -------------\n");
    printf("  1. Chai   : "); print_rupees(chai_paise);   printf("\n");
    printf("  2. Samosa : "); print_rupees(samosa_paise); printf("\n");
    printf("  3. Dosa   : "); print_rupees(dosa_paise);   printf("\n");
    printf("=============================================\n");
    return 0;
}
