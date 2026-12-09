/* KABIR'S DEFECTIVE INTERACTIVE CALCULATOR */
#include <stdio.h>
#include "canteen_io.h"

int main(void)
{
    int price = read_int("");
    int qty   = read_int("Enter quantity: ");
    int total = price * qty;

    printf("Bill for %d items: Rs %d.%d\n", qty, total / 100);
    return 0;
}
