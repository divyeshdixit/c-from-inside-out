/* test_suite.c — Canteen Pro v18.0 Complete Automated Test Suite */
#include <stdio.h>
#include <string.h>
#include <limits.h>
/* Tests must always run with assertions enabled. */
#undef NDEBUG
#include <assert.h>
#include "menu.h"
#include "billing.h"
#include "storage.h"

static void test_menu_init_and_edge_cases(void)
{
    DynamicMenu m;
    assert(menu_init(NULL, 4) == 0);
    assert(menu_init(&m, 0)   == 0);
    assert(menu_init(&m, -5)  == 0);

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

static void test_menu_add_and_growth(void)
{
    DynamicMenu m;
    assert(menu_init(&m, 2) == 1);

    assert(menu_add(NULL, "Chai", 1250, 10) == 0);
    assert(menu_add(&m, NULL,    1250, 10) == 0);
    assert(menu_add(&m, "",      1250, 10) == 0);
    assert(menu_add(&m, "Chai",     0, 10) == 0);
    assert(menu_add(&m, "Chai",  -100, 10) == 0);
    assert(menu_add(&m, "Chai",  1250, -1) == 0);
    assert(m.count == 0);

    assert(menu_add(&m, "Chai",     1250, 30) == 1);
    assert(menu_add(&m, "Samosa",   1500, 20) == 1);
    assert(m.capacity == 2);

    assert(menu_add(&m, "Vada Pav", 2500, 15) == 1);
    assert(m.count == 3);
    assert(m.capacity == 4);
    assert(strcmp(m.items[0].name, "Chai") == 0);
    assert(strcmp(m.items[2].name, "Vada Pav") == 0);

    menu_destroy(&m);
}

static void test_billing(void)
{
    BillBreakdown b;

    /* Invalid inputs and overflow guard */
    assert(billing_calculate(1250, 2, "", NULL) == 0);
    assert(billing_calculate(0,    2, "", &b)   == 0);
    assert(billing_calculate(1250, 0, "", &b)   == 0);
    assert(billing_calculate(2500, INT_MAX, "", &b) == 0);

    /* Normal order without coupon */
    assert(billing_calculate(1250, 2, "", &b) == 1);
    assert(b.subtotal_paise == 2500);
    assert(b.discount_paise == 0);
    assert(b.payable_paise  == 2500);

    /* STUDENT10 coupon (10% off) */
    assert(billing_calculate(3500, 2, "STUDENT10", &b) == 1);
    assert(b.subtotal_paise == 7000);
    assert(b.discount_paise == 700);
    assert(b.payable_paise  == 6300);

    /* CHAI5 coupon (Rs 5.00 off only when subtotal >= Rs 20.00) */
    assert(billing_calculate(1250, 1, "CHAI5", &b) == 1);
    assert(b.discount_paise == 0);
    assert(b.payable_paise  == 1250);

    assert(billing_calculate(1250, 2, "CHAI5", &b) == 1);
    assert(b.discount_paise == 500);
    assert(b.payable_paise  == 2000);
}

static void test_storage_roundtrip(void)
{
    const char *test_file = "test_menu_tmp.txt";

    DynamicMenu saved;
    assert(menu_init(&saved, 2) == 1);
    assert(menu_add(&saved, "Chai",        1250, 30) == 1);
    assert(menu_add(&saved, "Masala Dosa", 3500, 10) == 1);
    assert(menu_save_file(&saved, test_file) == 1);
    menu_destroy(&saved);

    FILE *fp = fopen(test_file, "a");
    assert(fp != NULL);
    fprintf(fp, "\nCorruptedLine,not_a_number,5\n");
    fclose(fp);

    DynamicMenu loaded;
    assert(menu_init(&loaded, 2) == 1);
    assert(menu_load_file(&loaded, test_file) == 1);
    assert(loaded.count == 2);
    assert(strcmp(loaded.items[0].name, "Chai") == 0);
    assert(strcmp(loaded.items[1].name, "Masala Dosa") == 0);
    assert(loaded.items[1].price_paise == 3500);
    assert(loaded.items[1].stock == 10);

    menu_destroy(&loaded);
    remove(test_file);
}

int main(void)
{
    test_menu_init_and_edge_cases();
    test_menu_add_and_growth();
    test_billing();
    test_storage_roundtrip();

    printf("==================================================\n");
    printf("   CANTEEN PRO v18.0: ALL UNIT TESTS PASSED!      \n");
    printf("==================================================\n");
    return 0;
}
