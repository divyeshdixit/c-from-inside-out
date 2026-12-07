/* billing.h — Pure, unit-testable exact-paise billing calculations */
#ifndef BILLING_H
#define BILLING_H

typedef struct {
    int subtotal_paise;
    int discount_paise;
    int payable_paise;
} BillBreakdown;

/* Computes exact subtotal, coupon discount, and non-negative payable total.
 * Returns 1 on success, 0 on invalid inputs or integer overflow. */
int billing_calculate(int unit_price_paise, int qty,
                      const char *coupon, BillBreakdown *out_bill);

#endif /* BILLING_H */
