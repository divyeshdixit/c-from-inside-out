/* KABIR'S DEFECTIVE GST CALCULATION */
int bill_paise = 3500;
int gst_paise  = (5 / 100) * bill_paise;   /* BUG: 5 / 100 truncates to 0! */

/* REPAIRED VERSION: Multiply first, then divide */
int fixed_gst  = (bill_paise * 5) / 100;   /* 17500 / 100 = 175 paise (Rs 1.75) */
