/* Pattern 1: Aggregation (Total Inventory Value) */
int total_shelf_paise = 0;
for (int i = 0; i < MENU_COUNT; i = i + 1) {
    total_shelf_paise = total_shelf_paise + (prices_paise[i] * stock[i]);
}

/* Pattern 2: Linear Search (Lowest Remaining Stock) */
int min_idx = 0;
for (int i = 1; i < MENU_COUNT; i = i + 1) {
    if (stock[i] < stock[min_idx]) {
        min_idx = i;
    }
}

/* Pattern 3: Exact-Match Linear Search (-1 if not found) */
int found_idx = -1;
for (int i = 0; i < MENU_COUNT; i = i + 1) {
    if (prices_paise[i] == 2500) {
        found_idx = i;
        break;
    }
}
