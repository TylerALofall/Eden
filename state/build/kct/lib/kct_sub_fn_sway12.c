/* NOTE 101 | CLAYFIELD | fn_sway12. BY: K3. */
long fn_sway12(long beat) { long ph; ph = beat % 12; if (ph < 4) { return 100 + ph; } if (ph < 8) { return 104 - (ph - 4); } return 100 - (ph - 8); }
