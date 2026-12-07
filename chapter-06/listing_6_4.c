#include <stdio.h>

int main(void)
{
    for (int table = 1; table <= 3; table = table + 1) {
        printf("Table %d -> ", table);
        for (int item = 1; item <= 2; item = item + 1) {
            printf("Item %d  ", item);
        }
        printf("\n");
    }
    return 0;
}
