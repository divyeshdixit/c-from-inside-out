typedef struct {
    char name[32];
    int  price_paise;   /* Exact integer paise — never float! */
    int  stock;
} MenuItem;

typedef struct {
    char customer[32];
    char item_name[32];
    int  qty;
    int  payable_paise;
} Order;
