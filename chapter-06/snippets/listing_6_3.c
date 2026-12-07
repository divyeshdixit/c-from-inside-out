/* Counting loop with for (known number of passes) */
int total_paise = 0;
for (int i = 1; i <= item_count; i = i + 1) {
    int price_paise = read_int("Enter item price (paise): ");
    total_paise = total_paise + price_paise;
}

/* Sentinel loop with while (repeat until cashier types 0) */
int order_total = 0;
int price = read_int("Enter item price in paise (0 to finish): ");
while (price > 0) {
    order_total = order_total + price;
    price = read_int("Next item price in paise (0 to finish): ");
}
