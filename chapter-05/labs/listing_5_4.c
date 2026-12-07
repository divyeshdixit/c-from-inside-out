/* KABIR'S DEFECTIVE ELIGIBILITY CHECKER */
#include <stdio.h>

int main(void)
{
    int coupon_code = 0;
    int qty = 100;
    int total_paise = 5000;

    if (coupon_code = 99) {                  /* Defect 1: = instead of == */
        printf("Free samosa granted!\n");
    }
    if (1 <= qty <= 20) {                    /* Defect 2: chained inequality */
        printf("Quantity %d accepted.\n", qty);
    }
    if (total_paise >= 10000); {             /* Defect 3: stray semicolon! */
        printf("10%% discount applied!\n");
    }
    return 0;
}
