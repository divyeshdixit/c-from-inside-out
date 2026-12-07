if (total_paise >= 20000) {
    discount_paise = (total_paise * 15) / 100;
} else if (total_paise >= 10000) {
    if (has_id == 1) {
        discount_paise = (total_paise * 10) / 100;
    } else {
        discount_paise = 0;
    }
} else {
    discount_paise = 0;
}
