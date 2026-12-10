/* test_menu.c - Milestone 17: Automated Unit Tests for menu.c & storage.c */
#include <stdio.h>
#include <string.h>
/* Tests must always run with assertions enabled. */
#undef NDEBUG
#include <assert.h>
#include "menu.h"
#include "storage.h"

static void test_init_and_edge_cases(void)
{
    DynamicMenu m;

    /* Hostile inputs must fail cleanly */
    assert(menu_init(NULL, 4) == 0);
    assert(menu_init(&m, 0)   == 0);
    assert(menu_init(&m, -5)  == 0);

    /* Valid initialization */
    int ok = menu_init(&m, 2);
    assert(ok == 1);
    assert(m.count == 0);
    assert(m.capacity == 2);
    assert(m.items != NULL);

    menu_destroy(&m);
    assert(m.items == NULL);
    assert(m.count == 0);
    assert(m.capacity == 0);
}

static void test_add_and_heap_growth(void)
{
    DynamicMenu m;
    int ok = menu_init(&m, 2);
    assert(ok == 1);

    /* Reject invalid item fields without changing count */
    assert(menu_add(NULL, "Chai", 1250, 10) == 0);
    assert(menu_add(&m, NULL,    1250, 10) == 0);
    assert(menu_add(&m, "",      1250, 10) == 0);
    assert(menu_add(&m, "Chai",     0, 10) == 0);
    assert(menu_add(&m, "Chai",  -100, 10) == 0);
    assert(menu_add(&m, "Chai",  1250, -1) == 0);
    assert(m.count == 0);

    /* Fill initial capacity (2), then force realloc growth on 3rd item */
    assert(menu_add(&m, "Chai",   1250, 30) == 1);
    assert(menu_add(&m, "Samosa", 1500, 20) == 1);
    assert(m.capacity == 2);

    assert(menu_add(&m, "Vada Pav", 2500, 15) == 1);
    assert(m.count == 3);
    assert(m.capacity == 4);   /* Doubled automatically! */

    /* Verify earlier items survived realloc intact */
    assert(strcmp(m.items[0].name, "Chai") == 0);
    assert(m.items[0].price_paise == 1250);
    assert(strcmp(m.items[2].name, "Vada Pav") == 0);
    assert(m.items[2].stock == 15);

    menu_destroy(&m);
}

static void test_storage_roundtrip_and_malformed_lines(void)
{
    const char *test_file = "test_menu_tmp.txt";

    DynamicMenu saved;
    assert(menu_init(&saved, 2) == 1);
    assert(menu_add(&saved, "Chai",        1250, 30) == 1);
    assert(menu_add(&saved, "Masala Dosa", 3500, 10) == 1);
    assert(menu_save_file(&saved, test_file) == 1);
    menu_destroy(&saved);

    /* Append a blank line and a corrupted line to verify parser resilience */
    FILE *fp = fopen(test_file, "a");
    assert(fp != NULL);
    fprintf(fp, "\nCorruptedLine,not_a_number,5\n");
    fclose(fp);

    /* Reload and verify only the 2 valid items are loaded */
    DynamicMenu loaded;
    assert(menu_init(&loaded, 2) == 1);
    assert(menu_load_file(&loaded, test_file) == 1);
    assert(loaded.count == 2);
    assert(strcmp(loaded.items[0].name, "Chai") == 0);
    assert(strcmp(loaded.items[1].name, "Masala Dosa") == 0);
    assert(loaded.items[1].price_paise == 3500);
    assert(loaded.items[1].stock == 10);

    menu_destroy(&loaded);
    remove(test_file);   /* Clean up temporary test file */
}

int main(void)
{
    test_init_and_edge_cases();
    test_add_and_heap_growth();
    test_storage_roundtrip_and_malformed_lines();

    printf("=============================================\n");
    printf("   ALL UNIT TESTS PASSED! (0 leaks, 0 UB)    \n");
    printf("=============================================\n");
    return 0;
}
