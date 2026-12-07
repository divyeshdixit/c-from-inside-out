/* KABIR'S DEFECTIVE POINTER-PARAMETER PROGRAM — Spot All Three Defects */
#include <stdio.h>

void hike_all(int *prices)                          /* Defect 1: Missing explicit count! */
{
    int n = sizeof(prices) / sizeof(prices[0]);     /* Evaluates pointer size, not 4! */
    for (int i = 0; i < n; i = i + 1) {
        prices[i] = prices[i] + 200;
    }
}

void print_first(const int *prices, int count)
{
    if (count > 0) {
        prices[0] = 0;                              /* Defect 2: Writing through const int *! */
        printf("First: %d\n", prices[0]);
    }
}

int main(void)
{
    int menu[4] = { 1250, 1500, 2500, 3500 };
    hike_all(menu);
    print_first(menu, 4);
    /* Defect 3: Calling swap(menu[0], menu[1]) without & */
    return 0;
}
