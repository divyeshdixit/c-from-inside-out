/* KABIR'S DEFECTIVE INTERACTIVE CALCULATOR */
#include <stdio.h>
#include "canteen_io.h"

int main(void)
{
    int price = read_int("");                              /* Defect 1: Blank prompt! */
    int qty   = read_int("Enter quantity: ");
    int total = price * qty;

    printf("Bill for %d items: Rs %d.%d\n", qty, total / 100); /* Defect 2 & 3! */
    return 0;
}
