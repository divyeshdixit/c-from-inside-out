#include <stdio.h>

int main(void)
{
    int total_paise = 0;

    for (int i = 1; i <= 2; i = i + 1) {
        int total_paise = 0;            /* Look closely here! */
        int item_paise = 1500;
        total_paise = total_paise + item_paise;
    }

    printf("Receipt Total: Rs %d.%02d\n",
           total_paise / 100, total_paise % 100);
    return 0;
}
