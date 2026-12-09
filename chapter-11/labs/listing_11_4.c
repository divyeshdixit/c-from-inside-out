/* KABIR'S DEFECTIVE POINTER-PARAMETER PROGRAM - Spot All Three Defects */
#include <stdio.h>

void hike_all(int *prices)
{
    int n = sizeof(prices) / sizeof(prices[0]);
    for (int i = 0; i < n; i = i + 1) {
        prices[i] = prices[i] + 200;
    }
}

void swap_ints(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void print_first(const int *prices, int count)
{
    if (count > 0) {
        prices[0] = 0;
        printf("First: %d\n", prices[0]);
    }
}

int main(void)
{
    int menu[4] = { 1250, 1500, 2500, 3500 };
    hike_all(menu);
    swap_ints(menu[0], menu[1]);
    print_first(menu, 4);
    return 0;
}
