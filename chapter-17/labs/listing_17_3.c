/* KABIR'S DEFECTIVE BILLING & TEST SNIPPET — Spot All Three Hidden Bugs */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int calc_final_bill(int subtotal_paise, int flat_coupon_paise)
{
    /* Defect 1: If flat_coupon_paise > subtotal_paise, returns a NEGATIVE bill! */
    return subtotal_paise - flat_coupon_paise;
}

int main(void)
{
    int *bills = malloc(3 * sizeof(int));
    if (bills == NULL) {
        return 1;
    }

    /* Defect 2: Side effect inside assert() — vanishes under -DNDEBUG! */
    assert((bills[0] = calc_final_bill(4500, 5000)) <= 4500);

    /* Defect 3: Off-by-one write to bills[3] (ASan heap-buffer-overflow!) */
    for (int i = 0; i <= 3; i = i + 1) {
        bills[i] = 1000;
    }

    free(bills);
    printf("Done\n");
    return 0;
}
