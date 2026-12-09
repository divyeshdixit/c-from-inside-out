/* KABIR'S DEFECTIVE STRUCT PROGRAM - Spot All Three Defects */
#include <stdio.h>

typedef struct {
    char name[32];
    int  price_paise;
    int  stock;
} MenuItem

void discount_item(MenuItem item)
{
    item->price_paise = item->price_paise - 200;
}

int main(void)
{
    MenuItem chai = { "Chai", 1250, 30 };
    discount_item(&chai);
    printf("%s: %d\n", chai.name, chai.price_paise);
    return 0;
}
