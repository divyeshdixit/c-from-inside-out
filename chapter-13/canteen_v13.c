/* canteen_v13.c - Milestone 13: Unified MenuItem Inventory & Order Records */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "canteen_io.h"

#define MENU_COUNT 4

typedef struct {
    char name[32];
    int  price_paise;
    int  stock;
} MenuItem;

typedef struct {
    char customer[32];
    char item_name[32];
    int  qty;
    int  subtotal_paise;
    int  discount_paise;
    int  payable_paise;
} Order;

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

void print_menu(const MenuItem *menu, int count)
{
    printf("\n--------------- CANTEEN MENU ---------------\n");
    for (int i = 0; i < count; i = i + 1) {
        printf("  [%d] %-12s | ", i, menu[i].name);
        print_rupees(menu[i].price_paise);
        printf(" | Stock: %2d\n", menu[i].stock);
    }
    printf("--------------------------------------------\n");
}

/* Swapping two MenuItem structs moves name, price, AND stock together! */
void swap_items(MenuItem *a, MenuItem *b)
{
    if (a == NULL || b == NULL) {
        return;
    }
    MenuItem temp = *a;
    *a = *b;
    *b = temp;
}

/* Processes an order, updates stock in place, and fills *out_order */
int place_order(MenuItem *item, const char *customer,
                int qty, const char *coupon, Order *out_order)
{
    if (item == NULL || customer == NULL || coupon == NULL || out_order == NULL) {
        return 0;
    }
    if (qty <= 0 || qty > item->stock) {
        return 0;
    }

    int subtotal = item->price_paise * qty;
    int discount = 0;
    if (strcmp(coupon, "STUDENT10") == 0) {
        discount = (subtotal * 10) / 100;
    }

    item->stock = item->stock - qty;
    assert(item->stock >= 0);

    snprintf(out_order->customer,  sizeof(out_order->customer),  "%s", customer);
    snprintf(out_order->item_name, sizeof(out_order->item_name), "%s", item->name);
    out_order->qty            = qty;
    out_order->subtotal_paise = subtotal;
    out_order->discount_paise = discount;
    out_order->payable_paise  = subtotal - discount;
    return 1;
}

void print_order_receipt(const Order *ord)
{
    if (ord == NULL) {
        return;
    }
    printf("\n============ ORDER RECEIPT =================\n");
    printf("Customer : %s\n", ord->customer);
    printf("Item     : %s x %d\n", ord->item_name, ord->qty);
    printf("Subtotal : "); print_rupees(ord->subtotal_paise); printf("\n");
    printf("Discount : "); print_rupees(ord->discount_paise); printf("\n");
    printf("Payable  : "); print_rupees(ord->payable_paise);  printf("\n");
    printf("============================================\n");
}

int main(void)
{
    MenuItem menu[MENU_COUNT] = {
        { .name = "Chai",        .price_paise = 1250, .stock = 30 },
        { .name = "Samosa",      .price_paise = 1500, .stock = 20 },
        { .name = "Vada Pav",    .price_paise = 2500, .stock = 15 },
        { .name = "Masala Dosa", .price_paise = 3500, .stock = 10 }
    };

    printf("============================================\n");
    printf("   CANTEEN BILLING SYSTEM v13.0 (STRUCTS)   \n");
    printf("============================================\n");

    /* Promote Masala Dosa to slot 0: name, price, and stock move together! */
    swap_items(&menu[0], &menu[3]);
    print_menu(menu, MENU_COUNT);

    char customer[32];
    char coupon[32];
    read_line("Customer name: ", customer, sizeof(customer));
    if (strlen(customer) == 0) {
        snprintf(customer, sizeof(customer), "%s", "Guest");
    }

    int code = read_int("Enter item code (0-3): ");
    int qty  = read_int("Enter quantity:        ");
    if (code < 0 || code >= MENU_COUNT) {
        printf("Invalid item code.\n");
        return 1;
    }

    read_line("Coupon code (or press Enter): ", coupon, sizeof(coupon));

    Order current_order = { 0 };
    if (!place_order(&menu[code], customer, qty, coupon, &current_order)) {
        printf("Order failed: invalid quantity or insufficient stock.\n");
        return 1;
    }

    print_order_receipt(&current_order);
    print_menu(menu, MENU_COUNT);
    return 0;
}
