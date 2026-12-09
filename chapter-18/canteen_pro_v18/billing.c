/* billing.c - Exact-paise billing implementation */
#include "billing.h"
#include <limits.h>
#include <string.h>

int billing_calculate(int unit_price_paise, int qty,
                      const char *coupon, BillBreakdown *out_bill)
{
    if (out_bill == NULL || unit_price_paise <= 0 || qty <= 0) {
        return 0;
    }
    /* Guard against signed integer overflow before multiplying */
    if (qty > INT_MAX / unit_price_paise) {
        return 0;
    }

    int subtotal = unit_price_paise * qty;
    int discount = 0;

    if (coupon != NULL) {
        if (strcmp(coupon, "STUDENT10") == 0) {
            discount = subtotal / 10;   /* 10% off; dividing cannot overflow */
        } else if (strcmp(coupon, "CHAI5") == 0 && subtotal >= 2000) {
            discount = 500;
        }
    }

    /* Never allow a discount to produce a negative bill */
    if (discount > subtotal) {
        discount = subtotal;
    }

    out_bill->subtotal_paise = subtotal;
    out_bill->discount_paise = discount;
    out_bill->payable_paise  = subtotal - discount;
    return 1;
}
