#include <stdio.h>
#include <string.h>

int main(void)
{
    char customer[32];

    printf("Customer name: ");
    if (fgets(customer, sizeof(customer), stdin) != NULL) {
        customer[strcspn(customer, "\n")] = '\0';   /* Strip trailing '\n' safely */
        printf("Order ready for: %s!\n", customer);
    }
    return 0;
}
