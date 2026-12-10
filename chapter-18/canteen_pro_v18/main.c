/* main.c - Canteen Pro v18.0: Complete Modular CLI Application */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "canteen_io.h"
#include "menu.h"
#include "billing.h"
#include "storage.h"

static void read_line(const char *prompt, char *out_buf, size_t buf_size)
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

/* Sums total all-time revenue from sales CSV (customer,item,qty,payable) */
static int sum_sales_revenue(const char *sales_file, int *out_orders, int *out_total)
{
    if (sales_file == NULL || out_orders == NULL || out_total == NULL) {
        return 0;
    }
    FILE *fp = fopen(sales_file, "r");
    if (fp == NULL) {
        *out_orders = 0;
        *out_total  = 0;
        return 1;   /* No sales recorded yet is valid */
    }
    int orders = 0;
    int total  = 0;
    char line[160];
    while (fgets(line, sizeof(line), fp) != NULL) {
        char cust[32], item[32];
        int qty = 0, payable = 0;
        if (sscanf(line, "%31[^,],%31[^,],%d,%d", cust, item, &qty, &payable) == 4) {
            if (payable >= 0) {
                orders = orders + 1;
                total  = total + payable;
            }
        }
    }
    fclose(fp);
    *out_orders = orders;
    *out_total  = total;
    return 1;
}

int main(int argc, char *argv[])
{
    if (argc >= 2 && strcmp(argv[1], "--help") == 0) {
        printf("Usage: %s [menu_file] [sales_file]\n", argv[0]);
        return 0;
    }

    const char *menu_file  = (argc >= 2) ? argv[1] : "menu.txt";
    const char *sales_file = (argc >= 3) ? argv[2] : "sales.txt";

    DynamicMenu menu;
    if (!menu_init(&menu, 4)) {
        printf("Fatal error: Out of memory.\n");
        return 1;
    }

    printf("====================================================\n");
    printf("   CANTEEN PRO v18.0 - COMPLETE C17 CAPSTONE        \n");
    printf("   Menu File: %-16s | Sales: %s\n", menu_file, sales_file);
    printf("====================================================\n");

    if (menu_load_file(&menu, menu_file) && menu.count > 0) {
        printf("[Loaded %d menu items from %s]\n", menu.count, menu_file);
    } else {
        printf("[Seeding default menu into %s]\n", menu_file);
        if (!menu_add(&menu, "Chai",        1250, 30) ||
            !menu_add(&menu, "Samosa",      1500, 20) ||
            !menu_add(&menu, "Vada Pav",    2500, 15) ||
            !menu_add(&menu, "Masala Dosa", 3500, 10)) {
            printf("Fatal error: Could not create the default menu.\n");
            menu_destroy(&menu);
            return 1;
        }
        if (!menu_save_file(&menu, menu_file)) {
            printf("Warning: Could not save %s.\n", menu_file);
        }
    }

    int running = 1;
    while (running == 1) {
        menu_print(&menu);
        printf("Actions: [1] Sell  [2] Add Snack  [3] Revenue Report  [0] Exit\n");
        int choice = read_int("Choose action: ");

        if (choice == 1) {
            char customer[32], coupon[32];
            read_line("  Customer name: ", customer, sizeof(customer));
            if (strlen(customer) == 0) {
                snprintf(customer, sizeof(customer), "%s", "Guest");
            }
            if (strchr(customer, ',') != NULL) {   /* commas break the CSV file */
                printf("  Order rejected: customer name cannot contain a comma.\n");
                continue;
            }
            int code = read_int("  Item code:     ");
            int qty  = read_int("  Quantity:      ");

            if (code < 0 || code >= menu.count || qty <= 0 ||
                qty > menu.items[code].stock) {
                printf("  Order rejected: invalid code, quantity, or stock.\n");
                continue;
            }
            read_line("  Coupon (STUDENT10 / CHAI5 / Enter): ", coupon, sizeof(coupon));

            MenuItem *it = &menu.items[code];
            BillBreakdown bill = { 0 };
            if (!billing_calculate(it->price_paise, qty, coupon, &bill)) {
                printf("  Billing error: overflow or invalid price.\n");
                continue;
            }

            it->stock = it->stock - qty;
            assert(it->stock >= 0);

            printf("  Subtotal: "); print_rupees(bill.subtotal_paise);
            printf(" | Discount: "); print_rupees(bill.discount_paise);
            printf(" | Payable: "); print_rupees(bill.payable_paise);
            printf("\n");

            if (!log_sale_file(sales_file, customer, it->name, qty,
                               bill.payable_paise)) {
                printf("  Warning: Could not write to %s!\n", sales_file);
            }
            if (!menu_save_file(&menu, menu_file)) {
                printf("  Warning: Could not save %s!\n", menu_file);
            }
        } else if (choice == 2) {
            char name[32];
            read_line("  New snack name (no commas): ", name, sizeof(name));
            int price = read_int("  Price in paise (e.g. 2000): ");
            int stock = read_int("  Initial stock:              ");
            if (!menu_add(&menu, name, price, stock)) {
                printf("  Could not add snack (check name, price, stock).\n");
            } else if (menu_save_file(&menu, menu_file)) {
                printf("  Added and saved '%s'!\n", name);
            } else {
                printf("  Added '%s', but could not save %s!\n", name, menu_file);
            }
        } else if (choice == 3) {
            int orders = 0, total = 0;
            if (sum_sales_revenue(sales_file, &orders, &total)) {
                printf("\n--- REVENUE SUMMARY (%s) ---\n", sales_file);
                printf("  Completed Orders : %d\n", orders);
                printf("  Total Revenue    : "); print_rupees(total); printf("\n");
                printf("------------------------------------\n");
            }
        } else if (choice == 0) {
            running = 0;
        }
    }

    int saved = menu_save_file(&menu, menu_file);
    menu_destroy(&menu);
    if (!saved) {
        printf("Warning: Could not save %s!\n", menu_file);
        return 1;
    }
    printf("All data saved and heap memory freed cleanly. Goodbye!\n");
    return 0;
}
