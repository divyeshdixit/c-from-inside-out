/* SAFE RESIZE PATTERN: Double capacity whenever count == capacity */
if (capacity > INT_MAX / 2) {
    printf("Error: Menu is too large to grow any further.\n");
} else {
    int new_capacity = capacity * 2;
    MenuItem *tmp = realloc(menu, (size_t)new_capacity * sizeof(MenuItem));
    if (tmp == NULL) {
        printf("Error: Could not grow menu. Existing %d items are still safe!\n",
               count);
        /* menu is STILL valid and can still be saved or freed cleanly! */
    } else {
        menu = tmp;
        capacity = new_capacity;
    }
}
