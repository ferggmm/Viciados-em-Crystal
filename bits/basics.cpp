x & -x          // lowbit: aisla el bit menos significativo encendido
x & (x - 1)     // apaga el bit menos significativo encendido
x == (x & -x)   // ¿x es potencia de 2?
(x != 0) && ((x & (x - 1)) == 0)  // idem, evitando false con x=0
//Iterar bits encendidos
for (unsigned m = mask; m; m &= m - 1) {
    unsigned b = __builtin_ctz(m); // índice del bit menos significativo
    // usa b…
}
//Iterar todas las submáscaras de m
for (int s = m; s; s = (s - 1) & m) { /* ... */ }
// e incluye s=0 si hace falta (procesa luego fuera del bucle)
//Contar/posicionar bits “a mano” (C++20 <bit>)
bool power2 = std::has_single_bit(x);
int  ones   = std::popcount(x);
int  lz     = std::countl_zero(x);  // leading zeros
int  tz     = std::countr_zero(x);  // trailing zeros
auto ceilp2 = std::bit_ceil(x);     // ⩾ x
auto floorp2= std::bit_floor(x);    // ⩽ x
