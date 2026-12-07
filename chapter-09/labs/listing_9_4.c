/* KABIR'S DEFECTIVE ARRAY AUDIT */
#include <stdio.h>

int main(void)
{
    int stock[4] = { 30, 20, 15, 10 };
    int total_units = 0;
    int min_stock = 0;                         /* Defect 1: Seeded with 0! */

    for (int i = 1; i <= 4; i = i + 1) {       /* Defect 2 & 3: Skips [0], hits [4]! */
        total_units = total_units + stock[i];
        if (stock[i] < min_stock) {
            min_stock = stock[i];
        }
    }

    printf("Total units: %d, Lowest stock: %d\n", total_units, min_stock);
    return 0;
}
