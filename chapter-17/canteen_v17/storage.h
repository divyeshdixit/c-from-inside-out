/* storage.h — Public interface for persistent CSV menu & sales files */
#ifndef STORAGE_H
#define STORAGE_H

#include "menu.h"

int menu_save_file(const DynamicMenu *m, const char *filename);
int menu_load_file(DynamicMenu *m, const char *filename);
int log_sale_file(const char *filename, const char *customer,
                  const char *item_name, int qty, int payable_paise);

#endif /* STORAGE_H */
