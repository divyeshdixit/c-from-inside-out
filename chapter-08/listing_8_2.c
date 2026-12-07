#include <stdio.h>

void apply_bonus(int bill)
{
    bill = bill - 500;
    printf("Inside apply_bonus: Rs %d.%02d\n", bill / 100, bill % 100);
}

int main(void)
{
    int my_bill = 4500;
    apply_bonus(my_bill);
    printf("Back in main:       Rs %d.%02d\n", my_bill / 100, my_bill % 100);
    return 0;
}
