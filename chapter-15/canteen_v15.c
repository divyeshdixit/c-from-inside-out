/* canteen_v15.c - Milestone 15: Persistent Menu & Daily Sales Ledger */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <assert.h>
#include "canteen_io.h"

#define MENU_FILE  "menu.txt"
#define SALES_FILE "sales.txt"

typedef struct {
    char name[32];
    int  price_paise;
    int  stock;
} MenuItem;

typedef struct {
    MenuItem *items;
    int       count;
    int       capacity;
} DynamicMenu;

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

int menu_init(DynamicMenu *m, int initial_cap)
{
    if (m == NULL || initial_cap <= 0) {
        return 0;
    }
    m->items = calloc((size_t)initial_cap, sizeof(MenuItem));
    if (m->items == NULL) {
        m->count = 0;
        m->capacity = 0;
        return 0;
    }
    m->count = 0;
    m->capacity = initial_cap;
    return 1;
}

int menu_add(DynamicMenu *m, const char *name, int price_paise, int stock)
{
    if (m == NULL || name == NULL || strlen(name) == 0 ||
        strchr(name, ',') != NULL ||      /* a comma would break the CSV file */
        price_paise <= 0 || stock < 0) {
        return 0;
    }
    if (m->count == m->capacity) {
        if (m->capacity > INT_MAX / 2) {
            return 0;   /* Doubling would overflow int */
        }
        int new_cap = m->capacity * 2;
        MenuItem *tmp = realloc(m->items, (size_t)new_cap * sizeof(MenuItem));
        if (tmp == NULL) {
            return 0;
        }
        m->items = tmp;
        m->capacity = new_cap;
    }
    MenuItem *slot = &m->items[m->count];
    snprintf(slot->name, sizeof(slot->name), "%s", name);
    slot->price_paise = price_paise;
    slot->stock       = stock;
    m->count          = m->count + 1;
    return 1;
}

void menu_destroy(DynamicMenu *m)
{
    if (m == NULL) {
        return;
    }
    free(m->items);
    m->items    = NULL;
    m->count    = 0;
    m->capacity = 0;
}

void menu_print(const DynamicMenu *m)
{
    printf("\n----------- CANTEEN MENU (%d items) -----------\n", m->count);
    for (int i = 0; i < m->count; i = i + 1) {
        printf("  [%d] %-14s | ", i, m->items[i].name);
        print_rupees(m->items[i].price_paise);
        printf(" | Stock: %2d\n", m->items[i].stock);
    }
    printf("-----------------------------------------------\n");
}

/* Saves entire menu snapshot to disk using "w" (fresh snapshot) */
int menu_save_file(const DynamicMenu *m, const char *filename)
{
    if (m == NULL || filename == NULL) {
        return 0;
    }
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return 0;
    }
    for (int i = 0; i < m->count; i = i + 1) {
        fprintf(fp, "%s,%d,%d\n",
                m->items[i].name,
                m->items[i].price_paise,
                m->items[i].stock);
    }
    int ok = !ferror(fp);           /* Did every fprintf succeed? */
    if (fclose(fp) != 0) {          /* fclose flushes the buffer; it can fail too */
        ok = 0;
    }
    return ok;
}

/* Loads menu from disk using "r"; skips blank or malformed lines safely */
int menu_load_file(DynamicMenu *m, const char *filename)
{
    if (m == NULL || filename == NULL) {
        return 0;
    }
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return 0;   /* File does not exist yet; caller can seed defaults */
    }
    char line[128];
    while (fgets(line, sizeof(line), fp) != NULL) {
        char name[32];
        int  price_paise = 0;
        int  stock       = 0;
        if (sscanf(line, "%31[^,],%d,%d", name, &price_paise, &stock) == 3) {
            menu_add(m, name, price_paise, stock);
        }
    }
    fclose(fp);
    return 1;
}

/* Appends one completed order to sales.txt using "a" (preserves history!) */
int log_sale_file(const char *filename, const char *customer,
                  const char *item_name, int qty, int payable_paise)
{
    FILE *fp = fopen(filename, "a");
    if (fp == NULL) {
        return 0;
    }
    fprintf(fp, "%s,%s,%d,%d\n", customer, item_name, qty, payable_paise);
    int ok = !ferror(fp);
    if (fclose(fp) != 0) {
        ok = 0;
    }
    return ok;
}

int main(void)
{
    DynamicMenu menu;
    if (!menu_init(&menu, 4)) {
        printf("Fatal error: Could not allocate menu.\n");
        return 1;
    }

    printf("===============================================\n");
    printf("   PERSISTENT CANTEEN SYSTEM v15.0 (FILE I/O)  \n");
    printf("===============================================\n");

    if (menu_load_file(&menu, MENU_FILE) && menu.count > 0) {
        printf("[Loaded %d menu items from %s]\n", menu.count, MENU_FILE);
    } else {
        printf("[No existing %s found; seeding default menu]\n", MENU_FILE);
        if (!menu_add(&menu, "Chai",        1250, 30) ||
            !menu_add(&menu, "Samosa",      1500, 20) ||
            !menu_add(&menu, "Vada Pav",    2500, 15) ||
            !menu_add(&menu, "Masala Dosa", 3500, 10)) {
            printf("Fatal error: Could not create the default menu.\n");
            menu_destroy(&menu);
            return 1;
        }
        if (!menu_save_file(&menu, MENU_FILE)) {
            printf("Warning: Could not save %s.\n", MENU_FILE);
        }
    }

    int running = 1;
    while (running == 1) {
        menu_print(&menu);
        printf("Actions: [1] Sell Item  [2] Add New Snack  [0] Save & Exit\n");
        int choice = read_int("Choose action: ");

        if (choice == 1) {
            char customer[32];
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
            } else {
                MenuItem *it = &menu.items[code];
                int payable  = it->price_paise * qty;
                it->stock    = it->stock - qty;
                assert(it->stock >= 0);

                if (log_sale_file(SALES_FILE, customer, it->name, qty, payable)) {
                    printf("  Billed "); print_rupees(payable);
                    printf(" and logged to %s!\n", SALES_FILE);
                } else {
                    printf("  Warning: Could not write to %s!\n", SALES_FILE);
                }
                if (!menu_save_file(&menu, MENU_FILE)) {
                    printf("  Warning: Could not save %s!\n", MENU_FILE);
                }
            }
        } else if (choice == 2) {
            char name[32];
            read_line("  New snack name (no commas): ", name, sizeof(name));
            int price = read_int("  Price in paise (e.g. 2000): ");
            int stock = read_int("  Initial stock:              ");
            if (!menu_add(&menu, name, price, stock)) {
                printf("  Could not add snack (check name, price, stock).\n");
            } else if (menu_save_file(&menu, MENU_FILE)) {
                printf("  Saved '%s' permanently to %s!\n", name, MENU_FILE);
            } else {
                printf("  Added '%s', but could not save %s!\n", name, MENU_FILE);
            }
        } else if (choice == 0) {
            running = 0;
        }
    }

    /* Final save on exit: a safety net, even though every change was saved already. */
    int saved = menu_save_file(&menu, MENU_FILE);
    menu_destroy(&menu);
    if (!saved) {
        printf("Warning: Could not save %s!\n", MENU_FILE);
        return 1;
    }
    printf("Menu saved to %s and heap freed cleanly. See you tomorrow!\n", MENU_FILE);
    return 0;
}
