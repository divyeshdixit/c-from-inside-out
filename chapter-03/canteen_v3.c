/* canteen_v3.c — Milestone 3: Exact Order Total & Bill Split in Paise */
#include <stdio.h>

int main(void)
{
    int chai_paise   = 1250;   /* Rs 12.50 per masala chai */
    int samosa_paise = 1500;   /* Rs 15.00 per samosa */
    int parcel_paise = 500;    /* Rs  5.00 parcel box */

    int chai_qty   = 2;
    int samosa_qty = 1;

    int total_paise = (chai_paise * chai_qty)
                    + (samosa_paise * samosa_qty)
                    + parcel_paise;

    int friends = 2;
    int share_paise    = total_paise / friends;
    int leftover_paise = total_paise % friends;

    printf("=== Canteen Exact Paise Receipt ===\n");
    printf("Total Bill:      Rs %d.%02d\n", total_paise / 100, total_paise % 100);
    printf("Each of %d pays:  Rs %d.%02d\n",
           friends, share_paise / 100, share_paise % 100);
    printf("Unallocated:     %d paise\n", leftover_paise);
    return 0;
}
