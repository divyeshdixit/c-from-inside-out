/* canteen_v11.c - Milestone 11: Reaching Across Function Boundaries */
#include <stdio.h>
#include <assert.h>
#include "canteen_io.h"

#define MENU_COUNT 4

void print_rupees(int paise)
{
    printf("Rs %4d.%02d", paise / 100, paise % 100);
}

/* Read-only contract: const locks both arrays against accidental edits */
void print_menu(const int *prices, const int *stock, int count)
{
    printf("\nMenu: [0] Chai  [1] Samosa  [2] Vada Pav  [3] Masala Dosa\n");
    for (int i = 0; i < count; i = i + 1) {
        printf("  Code %d -> Price: ", i);
        print_rupees(prices[i]);
        printf("  | Stock: %2d\n", stock[i]);
    }
}

/* Mutating contract: swaps two caller integers via their addresses */
void swap_ints(int *a, int *b)
{
    if (a == NULL || b == NULL) {
        return;
    }
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* Multiple outputs: fills *out_share and *out_leftover; returns 1 on success */
int split_bill(int total_paise, int friends, int *out_share, int *out_leftover)
{
    if (total_paise < 0 || friends <= 0 ||
        out_share == NULL || out_leftover == NULL) {
        return 0;
    }
    *out_share    = total_paise / friends;
    *out_leftover = total_paise % friends;
    return 1;
}

/* Updates stock[code] in place and writes bill to *out_bill; returns 1 on success */
int sell_item(const int *prices, int *stock, int count,
              int code, int qty, int *out_bill)
{
    if (prices == NULL || stock == NULL || out_bill == NULL) {
        return 0;
    }
    if (code < 0 || code >= count || qty <= 0 || qty > stock[code]) {
        return 0;
    }
    stock[code] = stock[code] - qty;
    *out_bill   = prices[code] * qty;
    assert(stock[code] >= 0);
    return 1;
}

int main(void)
{
    int prices_paise[MENU_COUNT] = { 1250, 1500, 2500, 3500 };
    int stock[MENU_COUNT]        = {   30,   20,   15,   10 };

    printf("==================================================\n");
    printf("   MODULAR CANTEEN SYSTEM v11.0 (POINTER PARAMS)  \n");
    printf("==================================================\n");

    print_menu(prices_paise, stock, MENU_COUNT);

    int swap_opt = read_int("\nSwap Chai & Samosa prices for promo? (1=Yes, 0=No): ");
    if (swap_opt == 1) {
        swap_ints(&prices_paise[0], &prices_paise[1]);
        printf("Prices swapped across function boundary!\n");
        print_menu(prices_paise, stock, MENU_COUNT);
    }

    int code    = read_int("\nEnter item code to buy (0-3): ");
    int qty     = read_int("Enter quantity:               ");
    int friends = read_int("Split bill among how many?:   ");

    int bill_paise = 0;
    if (!sell_item(prices_paise, stock, MENU_COUNT, code, qty, &bill_paise)) {
        printf("Order failed: invalid code, quantity, or insufficient stock.\n");
        return 1;
    }

    int share = 0;
    int leftover = 0;
    if (split_bill(bill_paise, friends, &share, &leftover)) {
        printf("\n----------- ORDER RECEIPT -----------\n");
        printf("Total Bill : "); print_rupees(bill_paise); printf("\n");
        printf("Each Pays  : "); print_rupees(share);
        printf("  (Leftover: %d paise)\n", leftover);
        printf("-------------------------------------\n");
    }

    print_menu(prices_paise, stock, MENU_COUNT);
    return 0;
}
