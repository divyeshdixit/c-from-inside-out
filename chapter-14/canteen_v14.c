/* canteen_v14.c - Milestone 14: Dynamic Resizable Heap-Backed Menu */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <assert.h>
#include "canteen_io.h"

typedef struct {
    char name[32];
    int  price_paise;
    int  stock;
} MenuItem;

/* DynamicMenu owns the heap pointer 'items' */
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

/* Allocates initial heap array; returns 1 on success, 0 on failure */
int menu_init(DynamicMenu *m, int initial_capacity)
{
    if (m == NULL || initial_capacity <= 0) {
        return 0;
    }
    m->items = calloc((size_t)initial_capacity, sizeof(MenuItem));
    if (m->items == NULL) {
        m->count = 0;
        m->capacity = 0;
        return 0;
    }
    m->count = 0;
    m->capacity = initial_capacity;
    return 1;
}

/* Appends a new item, doubling heap capacity safely with realloc when full */
int menu_add(DynamicMenu *m, const char *name, int price_paise, int stock)
{
    if (m == NULL || name == NULL || price_paise <= 0 || stock < 0) {
        return 0;
    }
    if (m->count == m->capacity) {
        if (m->capacity > INT_MAX / 2) {
            return 0;   /* Doubling would overflow int */
        }
        int new_cap = m->capacity * 2;
        MenuItem *tmp = realloc(m->items, (size_t)new_cap * sizeof(MenuItem));
        if (tmp == NULL) {
            return 0;   /* Original m->items remains valid and un-leaked! */
        }
        m->items = tmp;
        m->capacity = new_cap;
        printf("  [Heap resized automatically -> new capacity: %d slots]\n",
               m->capacity);
    }

    MenuItem *slot = &m->items[m->count];
    snprintf(slot->name, sizeof(slot->name), "%s", name);
    slot->price_paise = price_paise;
    slot->stock       = stock;
    m->count          = m->count + 1;
    assert(m->count <= m->capacity);
    return 1;
}

/* Read-only helper: borrows const DynamicMenu * and NEVER calls free() */
void menu_print(const DynamicMenu *m)
{
    if (m == NULL) {
        return;
    }
    printf("\n----------- CANTEEN MENU (%d/%d slots) -----------\n",
           m->count, m->capacity);
    for (int i = 0; i < m->count; i = i + 1) {
        printf("  [%d] %-14s | ", i, m->items[i].name);
        print_rupees(m->items[i].price_paise);
        printf(" | Stock: %2d\n", m->items[i].stock);
    }
    printf("-------------------------------------------------\n");
}

/* Single cleanup point: releases heap block and clears dangling pointer */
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

int main(void)
{
    DynamicMenu menu;
    if (!menu_init(&menu, 4)) {
        printf("Fatal error: Could not allocate initial menu.\n");
        return 1;
    }

    /* Seed the 4 classic canteen items */
    menu_add(&menu, "Chai",        1250, 30);
    menu_add(&menu, "Samosa",      1500, 20);
    menu_add(&menu, "Vada Pav",    2500, 15);
    menu_add(&menu, "Masala Dosa", 3500, 10);

    printf("=================================================\n");
    printf("   DYNAMIC CANTEEN MENU SYSTEM v14.0 (HEAP)      \n");
    printf("=================================================\n");
    menu_print(&menu);

    int add_more = read_int("Add a new festival snack? (1=Yes, 0=Done): ");
    while (add_more == 1) {
        char name[32];
        read_line("  Snack name:                 ", name, sizeof(name));
        int price = read_int("  Price in paise (e.g. 2000): ");
        int stock = read_int("  Initial stock count:        ");

        if (menu_add(&menu, name, price, stock)) {
            printf("  Added '%s' successfully!\n", name);
        } else {
            printf("  Failed to add snack (invalid input or out of memory).\n");
        }
        menu_print(&menu);
        add_more = read_int("Add another festival snack? (1=Yes, 0=Done): ");
    }

    /* Owner cleans up heap memory cleanly before exiting */
    menu_destroy(&menu);
    printf("All heap memory freed cleanly. Goodbye!\n");
    return 0;
}
