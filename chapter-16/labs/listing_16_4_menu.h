/* menu.h - KABIR'S DEFECTIVE HEADER (Spot All Three Defects) */
typedef struct {
    char name[32];
    int  price_paise;
} MenuItem;

void print_rupees(int paise)
{
    printf("Rs %d.%02d", paise / 100, paise % 100);
}

int menu_count(void);

/* Terminal command */
/* $ gcc -std=c17 -Wall main.c -o canteen */
