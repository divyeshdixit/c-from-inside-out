#include <stdio.h>
#include <string.h>

int main(void)
{
    char item[5] = "Chai";   /* 4 visible characters + 1 byte for '\0' */

    printf("Item name : %s\n", item);
    printf("strlen    : %zu characters\n", strlen(item));
    printf("sizeof    : %zu bytes\n", sizeof(item));
    printf("ASCII 'C' : %d\n", item[0]);
    return 0;
}
