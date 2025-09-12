unsigned long long x = 0b1011000;
int ones = __builtin_popcountll(x); // 3
int tz   = __builtin_ctzll(x);// 3  (tres ceros al final)
int lz   = __builtin_clzll(x);// depende del ancho (64 bits)
int p    = __builtin_parityll(x);// 1 si #1s impar
int f    = __builtin_ffsll(x);// 4 (porque el primer 1 está en bit 3 → pos=4)