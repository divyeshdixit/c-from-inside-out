int main(int argc, char *argv[])
{
    /* Optional --help flag check */
    if (argc >= 2 && strcmp(argv[1], "--help") == 0) {
        printf("Usage: %s [menu_file] [sales_file]\n", argv[0]);
        return 0;
    }

    /* Fall back gracefully to default filenames if not provided */
    const char *menu_file  = (argc >= 2) ? argv[1] : "menu.txt";
    const char *sales_file = (argc >= 3) ? argv[2] : "sales.txt";
    /* ... */
}
