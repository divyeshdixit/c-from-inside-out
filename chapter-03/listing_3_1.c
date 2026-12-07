#include <stdio.h>

int main(void)
{
    int samosas = 7;
    int plates = 2;

    int per_plate = samosas / plates;   /* 3 whole samosas per plate */
    int leftover  = samosas % plates;   /* 1 samosa left over */

    printf("Per plate: %d, Left over: %d\n", per_plate, leftover);
    return 0;
}
