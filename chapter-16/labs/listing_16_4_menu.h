/* menu.h — KABIR'S DEFECTIVE HEADER (Spot All Three Defects) */
/* Defect 1: No #ifndef MENU_H include guard! */
typedef struct {
    char name[32];
    int  price_paise;
} MenuItem;

/* Defect 2: Non-static function BODY placed inside a .h file! */
void print_rupees(int paise)
{
    printf("Rs %d.%02d", paise / 100, paise % 100);
}

int menu_count(void);

/* Terminal command — Defect 3: Forgot menu.c! */
/* $ gcc -std=c17 -Wall main.c -o canteen */
