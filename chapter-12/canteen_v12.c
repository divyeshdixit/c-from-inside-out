/* canteen_v12.c - Milestone 12: Named Menu Items, Customer Names & Coupons */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "canteen_io.h"

#define MENU_COUNT 4

void print_rupees(int paise)
{
    printf("Rs %4d.%02d", paise / 100, paise % 100);
}

void read_line(const char *prompt, char *out_buf, size_t buf_size)
{
    printf("%s", prompt);
    if (fgets(out_buf, (int)buf_size, stdin) == NULL) {
        if (buf_size > 0) {
            out_buf[0] = '\0';
        }
        return;
    }
    size_t len = strcspn(out_buf, "\n");
    if (out_buf[len] == '\n') {
        out_buf[len] = '\0';                /* Whole line fitted: strip '\n' */
    } else {
        int ch;                              /* Line too long: discard the rest */
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
}

void print_menu(const char * const names[], const int *prices,
                const int *stock, int count)
{
    printf("\n--------------- CANTEEN MENU ---------------\n");
    for (int i = 0; i < count; i = i + 1) {
        printf("  [%d] %-12s | ", i, names[i]);
        print_rupees(prices[i]);
        printf(" | Stock: %2d\n", stock[i]);
    }
    printf("--------------------------------------------\n");
}

int main(void)
{
    const char *names[MENU_COUNT] = {
        "Chai", "Samosa", "Vada Pav", "Masala Dosa"
    };
    int prices_paise[MENU_COUNT] = { 1250, 1500, 2500, 3500 };
    int stock[MENU_COUNT]        = {   30,   20,   15,   10 };

    char customer[32];
    char coupon[32];

    printf("============================================\n");
    printf("   CANTEEN BILLING SYSTEM v12.0 (STRINGS)   \n");
    printf("============================================\n");

    read_line("Customer name: ", customer, sizeof(customer));
    if (strlen(customer) == 0) {
        snprintf(customer, sizeof(customer), "%s", "Guest");
    }

    print_menu(names, prices_paise, stock, MENU_COUNT);

    int code = read_int("Enter item code (0-3): ");
    int qty  = read_int("Enter quantity:        ");

    if (code < 0 || code >= MENU_COUNT || qty <= 0 || qty > stock[code]) {
        printf("Order failed: invalid item code, quantity, or insufficient stock.\n");
        return 1;
    }

    read_line("Coupon code (or press Enter to skip): ", coupon, sizeof(coupon));

    int subtotal = prices_paise[code] * qty;
    int discount = 0;
    if (strcmp(coupon, "STUDENT10") == 0) {
        discount = (subtotal * 10) / 100;
    }
    int payable = subtotal - discount;
    stock[code] = stock[code] - qty;
    assert(stock[code] >= 0 && payable >= 0);

    printf("\n============ CUSTOMER RECEIPT ==============\n");
    printf("Customer : %s\n", customer);
    printf("Item     : %s x %d\n", names[code], qty);
    printf("Subtotal : "); print_rupees(subtotal); printf("\n");
    printf("Discount : "); print_rupees(discount); printf("\n");
    printf("Payable  : "); print_rupees(payable);  printf("\n");
    printf("============================================\n");
    return 0;
}
