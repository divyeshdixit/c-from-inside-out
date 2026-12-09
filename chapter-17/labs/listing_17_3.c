/* KABIR'S DEFECTIVE BILLING & TEST SNIPPET - Spot All Three Hidden Bugs */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int calc_final_bill(int subtotal_paise, int flat_coupon_paise)
{
    return subtotal_paise - flat_coupon_paise;
}

int main(void)
{
    int *bills = malloc(3 * sizeof(int));
    if (bills == NULL) {
        return 1;
    }

    assert((bills[0] = calc_final_bill(4500, 5000)) <= 4500);

    for (int i = 0; i <= 3; i = i + 1) {
        bills[i] = 1000;
    }

    free(bills);
    printf("Done\n");
    return 0;
}
