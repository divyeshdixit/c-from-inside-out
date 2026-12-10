/* storage.c - File I/O implementation for menu.txt and sales.txt */
#include "storage.h"
#include <stdio.h>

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

int menu_load_file(DynamicMenu *m, const char *filename)
{
    if (m == NULL || filename == NULL) {
        return 0;
    }
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return 0;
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

int log_sale_file(const char *filename, const char *customer,
                  const char *item_name, int qty, int payable_paise)
{
    if (filename == NULL || customer == NULL || item_name == NULL) {
        return 0;
    }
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
