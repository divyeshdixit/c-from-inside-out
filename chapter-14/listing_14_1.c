#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[32];
    int  price_paise;
    int  stock;
} MenuItem;

int main(void)
{
    int count = 4;
    MenuItem *menu = calloc((size_t)count, sizeof(MenuItem));
    if (menu == NULL) {
        printf("Error: Out of memory!\n");
        return 1;
    }

    /* Use menu[0]..menu[3] just like an ordinary array! */
    menu[0].price_paise = 1250;
    menu[0].stock = 30;
    printf("Slot 0 price: Rs %d.%02d\n",
           menu[0].price_paise / 100, menu[0].price_paise % 100);

    free(menu);     /* Return heap memory when done */
    menu = NULL;    /* Prevent dangling pointer */
    return 0;
}
