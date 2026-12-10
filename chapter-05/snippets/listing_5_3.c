/* Combining conditions cleanly with && and || */
if (total_paise >= 20000) {
    discount_paise = (total_paise * 15) / 100;
} else if (total_paise >= 10000 && has_id == 1) {
    discount_paise = (total_paise * 10) / 100;
} else {
    discount_paise = 0;
}

bool gets_chutney = (samosa_qty > 0) || (dosa_qty > 0);
bool missing_id   = !(has_id == 1);
