#include <stdio.h>

/* Returns 1 on success, 0 if inputs or output pointers are invalid */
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

int main(void)
{
    int share = 0;
    int leftover = 0;

    if (split_bill(4500, 2, &share, &leftover)) {
        printf("Share: Rs %d.%02d | Leftover: %d paise\n",
               share / 100, share % 100, leftover);
    }
    return 0;
}
