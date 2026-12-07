/* KABIR'S DEFECTIVE PROGRAM */
#include <stdio.h>

int main(void)
{
    int stock = 20;
    int fresh_batch;
    int sold = 8;

    stock = stock + fresh_batch;   /* Defect 1: fresh_batch is uninitialized here! */
    fresh_batch = 15;              /* Defect 2: Assigned too late (sequencing bug) */
    int stock = stock - sold;      /* Defect 3: Redeclaration of stock with int */

    printf("Remaining samosas: %d\n", stock);
    return 0;
}
