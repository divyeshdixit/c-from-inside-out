/* KABIR'S DEFECTIVE HEAP PROGRAM — Spot All Four Defects */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[32];
    int  price_paise;
    int  stock;
} MenuItem;

int main(void)
{
    MenuItem *menu = malloc(2 * sizeof(MenuItem *));   /* Defect 1: sizeof pointer! */
    /* Defect 2: Never checks if (menu == NULL)! */

    menu[0].price_paise = 1250;

    menu = realloc(menu, 4 * sizeof(MenuItem));        /* Defect 3: Overwrites menu! */

    free(menu);
    printf("First price: %d\n", menu[0].price_paise);  /* Defect 4: Use-after-free! */
    return 0;
}
