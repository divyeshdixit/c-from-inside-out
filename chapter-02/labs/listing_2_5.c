/* KABIR'S DEFECTIVE PROGRAM */
#include <stdio.h>

int main(void)
{
    int stock = 20;
    int fresh_batch;
    int sold = 8;

    stock = stock + fresh_batch;
    fresh_batch = 15;
    int stock = stock - sold;

    printf("Remaining samosas: %d\n", stock);
    return 0;
}
