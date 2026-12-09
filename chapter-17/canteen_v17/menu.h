/* menu.h - Standard ISO C17 Include Guard Pattern */
#ifndef MENU_H
#define MENU_H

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

void print_rupees(int paise);
int  menu_init(DynamicMenu *m, int initial_cap);
int  menu_add(DynamicMenu *m, const char *name, int price_paise, int stock);
void menu_print(const DynamicMenu *m);
void menu_destroy(DynamicMenu *m);

#endif /* MENU_H */
