/* KABIR'S DEFECTIVE MODULAR PROGRAM */
#include <stdio.h>

void apply_student_discount(int subtotal, int has_id)
{
    int pct = 10;
    if (subtotal >= 10000 && has_id == 1) {
        subtotal = subtotal - (subtotal * pct) / 100;
    }
}

int main(void)
{
    int total = 12000;
    apply_student_discount(total, 1);
    printf("Applied %d%% discount!\n", pct);
    printf("Payable: Rs %d.%02d\n", total / 100, total % 100);
    return 0;
}
