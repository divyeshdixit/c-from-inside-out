#include <stdio.h>

struct MenuItem {
    char name[32];
    int  price_paise;
    int  stock;
};   /* <-- Don't forget this terminating semicolon! */

int main(void)
{
    /* Designated initializers (C99/C17): crystal-clear and order-safe */
    struct MenuItem chai = {
        .name        = "Chai",
        .price_paise = 1250,
        .stock       = 30
    };

    printf("%s costs Rs %d.%02d (%d in stock)\n",
           chai.name, chai.price_paise / 100, chai.price_paise % 100, chai.stock);
    return 0;
}
