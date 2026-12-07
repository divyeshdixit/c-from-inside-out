/* KABIR'S DEFECTIVE STRING PROGRAM — Spot All Three Defects */
#include <stdio.h>
#include <string.h>

int main(void)
{
    char code[6];                               /* Defect 1: Too small for 6 chars + \n + \0! */
    printf("Enter coupon code: ");
    fgets(code, sizeof(code), stdin);           /* Defect 2: Never strips trailing \n! */

    if (code == "CHAI10") {                     /* Defect 3: Compares addresses, not text! */
        printf("10%% discount unlocked!\n");
    } else {
        printf("Invalid coupon.\n");
    }
    return 0;
}
