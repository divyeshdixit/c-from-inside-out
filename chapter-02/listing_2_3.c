#include <stdio.h>

int main(void)
{
    int today_cups = 12;
    int backup_count = 0;

    backup_count = today_cups;
    today_cups = 20;

    printf("today_cups: %d, backup_count: %d\n", today_cups, backup_count);
    return 0;
}
