/* Inside menu.c — private helper hidden from all other .c files */
static int menu_grow(DynamicMenu *m)
{
    int new_cap = m->capacity * 2;
    MenuItem *tmp = realloc(m->items, (size_t)new_cap * sizeof(MenuItem));
    if (tmp == NULL) {
        return 0;
    }
    m->items    = tmp;
    m->capacity = new_cap;
    return 1;
}
