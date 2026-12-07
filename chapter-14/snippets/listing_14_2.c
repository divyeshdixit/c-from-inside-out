/* SAFE RESIZE PATTERN: Double capacity whenever count == capacity */
int new_capacity = capacity * 2;
MenuItem *tmp = realloc(menu, (size_t)new_capacity * sizeof(MenuItem));
if (tmp == NULL) {
    printf("Error: Could not grow menu. Existing %d items are still safe!\n", count);
    /* menu is STILL valid and can still be saved or freed cleanly! */
} else {
    menu = tmp;
    capacity = new_capacity;
}
