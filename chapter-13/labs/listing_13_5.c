/* KABIR'S DEFECTIVE STRUCT PROGRAM — Spot All Three Defects */
#include <stdio.h>

typedef struct {
    char name[32];
    int  price_paise;
    int  stock;
} MenuItem                                       /* Defect 1: Missing semicolon! */

void discount_item(MenuItem item)                /* Defect 2: Passed by value! */
{
    item->price_paise = item->price_paise - 200; /* Defect 3: Used -> on non-pointer! */
}

int main(void)
{
    MenuItem chai = { "Chai", 1250, 30 };
    discount_item(&chai);
    printf("%s: %d\n", chai.name, chai.price_paise);
    return 0;
}
