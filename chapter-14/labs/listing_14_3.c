/* KABIR'S DEFECTIVE HEAP PROGRAM - Spot All Four Defects */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[32];
    int  price_paise;
    int  stock;
} MenuItem;

int main(void)
{
    MenuItem *menu = malloc(2 * sizeof(MenuItem *));

    menu[0].price_paise = 1250;

    menu = realloc(menu, 4 * sizeof(MenuItem));

    free(menu);
    printf("First price: %d\n", menu[0].price_paise);
    return 0;
}
