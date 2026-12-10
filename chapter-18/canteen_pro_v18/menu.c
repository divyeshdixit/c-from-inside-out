/* menu.c - Implementation of DynamicMenu (heap-backed) */
#include "menu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

/* Private helper: internal linkage - visible ONLY inside menu.c */
static int menu_grow(DynamicMenu *m)
{
    if (m->capacity > INT_MAX / 2) {
        return 0;               /* Doubling would overflow int */
    }
    int new_cap = m->capacity * 2;
    MenuItem *tmp = realloc(m->items, (size_t)new_cap * sizeof(MenuItem));
    if (tmp == NULL) {
        return 0;
    }
    m->items    = tmp;
    m->capacity = new_cap;
    return 1;
}

void print_rupees(int paise)
{
    printf("Rs %4d.%02d", paise / 100, paise % 100);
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
    m->count    = 0;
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
    if (m->count == m->capacity && !menu_grow(m)) {
        return 0;
    }
    MenuItem *slot = &m->items[m->count];
    snprintf(slot->name, sizeof(slot->name), "%s", name);
    slot->price_paise = price_paise;
    slot->stock       = stock;
    m->count          = m->count + 1;
    return 1;
}

void menu_print(const DynamicMenu *m)
{
    if (m == NULL) {
        return;
    }
    printf("\n----------- CANTEEN MENU (%d items) -----------\n", m->count);
    for (int i = 0; i < m->count; i = i + 1) {
        printf("  [%d] %-14s | ", i, m->items[i].name);
        print_rupees(m->items[i].price_paise);
        printf(" | Stock: %2d\n", m->items[i].stock);
    }
    printf("-----------------------------------------------\n");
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
