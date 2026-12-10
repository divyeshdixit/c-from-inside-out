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

    int ok = !ferror(fp);           /* Did the write succeed? */
    if (fclose(fp) != 0) {          /* Closing flushes the buffer and can fail */
        ok = 0;
    }
    fp = NULL;
    if (!ok) {
        printf("Error: Could not write sales.txt.\n");
        return 1;
    }
    printf("Sale logged safely to sales.txt.\n");
    return 0;
}
