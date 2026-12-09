/* KABIR'S DEFECTIVE FILE PROGRAM - Spot All Four Defects */
#include <stdio.h>

int main(void)
{
    FILE *fp = fopen("sales.txt", "r");
    int total = 0;
    int bill  = 0;

    while (!feof(fp)) {
        fscanf(fp, "%d", &bill);
        total = total + bill;
    }

    printf("Loaded total: Rs %d.%02d\n", total / 100, total % 100);
    return 0;
}
