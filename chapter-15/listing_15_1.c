#include <stdio.h>

int main(void)
{
    /* Append a single daily summary line to sales.txt without erasing history */
    FILE *fp = fopen("sales.txt", "a");
    if (fp == NULL) {
        printf("Error: Could not open sales.txt for appending.\n");
        return 1;
    }

    fprintf(fp, "Day Summary: Rs 1450.00\n");

    fclose(fp);
    fp = NULL;
    printf("Sale logged safely to sales.txt.\n");
    return 0;
}
