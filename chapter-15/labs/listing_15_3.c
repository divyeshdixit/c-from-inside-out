/* KABIR'S DEFECTIVE FILE PROGRAM — Spot All Four Defects */
#include <stdio.h>

int main(void)
{
    FILE *fp = fopen("sales.txt", "r");         /* Defect 1: No NULL check! */
    int total = 0;
    int bill  = 0;

    while (!feof(fp)) {                         /* Defect 2: !feof reads last item twice! */
        fscanf(fp, "%d", &bill);                /* Defect 3: Ignores fscanf return value! */
        total = total + bill;
    }

    printf("Loaded total: Rs %d.%02d\n", total / 100, total % 100);
    /* Defect 4: Missing fclose(fp);! */
    return 0;
}
