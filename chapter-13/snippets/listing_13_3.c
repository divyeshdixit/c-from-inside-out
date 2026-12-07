/* Read-only contract: zero copying + compiler-enforced const lock */
void print_item(const MenuItem *item)
{
    if (item == NULL) {
        return;
    }
    printf("%-12s | Rs %4d.%02d | Stock: %2d\n",
           item->name,
           item->price_paise / 100, item->price_paise % 100,
           item->stock);
}

/* Mutating contract: updates caller's original struct in place */
void restock_item(MenuItem *item, int added_qty)
{
    if (item == NULL || added_qty <= 0) {
        return;
    }
    item->stock = item->stock + added_qty;
}
