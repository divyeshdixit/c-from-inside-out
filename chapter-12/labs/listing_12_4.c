/* KABIR'S DEFECTIVE STRING PROGRAM - Spot All Three Defects */
#include <stdio.h>
#include <string.h>

int main(void)
{
    char code[6];
    printf("Enter coupon code: ");
    fgets(code, sizeof(code), stdin);

    if (code == "CHAI10") {
        printf("10%% discount unlocked!\n");
    } else {
        printf("Invalid coupon.\n");
    }
    return 0;
}
