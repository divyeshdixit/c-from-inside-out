#include <stdio.h>

int main(void)
{
    int total_paise = 12000;
    int discount_paise = 0;

    if (total_paise >= 10000) {
        discount_paise = (total_paise * 10) / 100;
        printf("10%% discount applied!\n");
    } else {
        discount_paise = 0;
        printf("No discount applied.\n");
    }

    int final_paise = total_paise - discount_paise;
    printf("Final Bill: Rs %d.%02d\n", final_paise / 100, final_paise % 100);
    return 0;
}
