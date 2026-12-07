/* Reading menu.txt safely line by line */
char line[128];
while (fgets(line, sizeof(line), fp) != NULL) {
    char name[32];
    int  price_paise = 0;
    int  stock       = 0;

    if (sscanf(line, "%31[^,],%d,%d", name, &price_paise, &stock) == 3) {
        if (price_paise > 0 && stock >= 0) {
            menu_add(m, name, price_paise, stock);
        }
    }
    /* Blank or malformed lines are skipped cleanly without crashing! */
}
