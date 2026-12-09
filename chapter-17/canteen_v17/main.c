/* main.c - Milestone 16: Modular Multi-File Canteen Application */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "canteen_io.h"
#include "menu.h"
#include "storage.h"

#define MENU_FILE  "menu.txt"
#define SALES_FILE "sales.txt"

static void read_line(const char *prompt, char *out_buf, size_t buf_size)
{
    printf("%s", prompt);
    if (fgets(out_buf, (int)buf_size, stdin) != NULL) {
        out_buf[strcspn(out_buf, "\n")] = '\0';
    } else if (buf_size > 0) {
        out_buf[0] = '\0';
    }
}

int main(void)
{
    DynamicMenu menu;
    if (!menu_init(&menu, 4)) {
        printf("Fatal error: Could not allocate menu.\n");
        return 1;
    }

    printf("==================================================\n");
    printf("   MODULAR CANTEEN PROJECT v16.0 (MULTI-FILE C)   \n");
    printf("==================================================\n");

    if (menu_load_file(&menu, MENU_FILE) && menu.count > 0) {
        printf("[Loaded %d items from %s]\n", menu.count, MENU_FILE);
    } else {
        printf("[Seeding default menu into %s]\n", MENU_FILE);
        menu_add(&menu, "Chai",        1250, 30);
        menu_add(&menu, "Samosa",      1500, 20);
        menu_add(&menu, "Vada Pav",    2500, 15);
        menu_add(&menu, "Masala Dosa", 3500, 10);
        menu_save_file(&menu, MENU_FILE);
    }

    int running = 1;
    while (running == 1) {
        menu_print(&menu);
        printf("Actions: [1] Sell Item  [2] Add Snack  [0] Save & Exit\n");
        int choice = read_int("Choose action: ");

        if (choice == 1) {
            char customer[32];
            read_line("  Customer name: ", customer, sizeof(customer));
            if (strlen(customer) == 0) {
                snprintf(customer, sizeof(customer), "%s", "Guest");
            }
            int code = read_int("  Item code:     ");
            int qty  = read_int("  Quantity:      ");

            if (code < 0 || code >= menu.count || qty <= 0 ||
                qty > menu.items[code].stock) {
                printf("  Order rejected: invalid code, quantity, or stock.\n");
            } else {
                MenuItem *it = &menu.items[code];
                int payable  = it->price_paise * qty;
                it->stock    = it->stock - qty;
                assert(it->stock >= 0);

                log_sale_file(SALES_FILE, customer, it->name, qty, payable);
                menu_save_file(&menu, MENU_FILE);
                printf("  Billed "); print_rupees(payable); printf("!\n");
            }
        } else if (choice == 2) {
            char name[32];
            read_line("  New snack name (no commas): ", name, sizeof(name));
            int price = read_int("  Price in paise (e.g. 2000): ");
            int stock = read_int("  Initial stock:              ");
            if (menu_add(&menu, name, price, stock)) {
                menu_save_file(&menu, MENU_FILE);
                printf("  Added and saved '%s'!\n", name);
            }
        } else if (choice == 0) {
            running = 0;
        }
    }

    /* Final save on exit: a safety net, even though every change was saved already. */
    menu_save_file(&menu, MENU_FILE);
    menu_destroy(&menu);
    printf("Saved and exited cleanly.\n");
    return 0;
}
