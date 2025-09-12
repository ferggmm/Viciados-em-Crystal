//Declaración/creación
bitset<128> a;               // todo 0
bitset<128> b(string("1011")); // desde string (LSB es el final)
a.set(5); a.reset(9); a.flip(0);   // set/reset/flip bit i
a.set(); a.reset(); a.flip();      // todos

//Consultas útiles
a.test(i);   // bit i ?
a.any();     // ¿algún 1?
a.none();    // ¿todos 0?
a.all();     // ¿todos 1?
a.count();   // # de bits en 1

//Operadores / shifts (todos O(M/word))
auto c = a & b;  c = a | b;  c = a ^ b;  c = ~a;
a <<= 5;  a >>= 3;

//Conversiones
unsigned long  u = a.to_ulong();     // lanza si no cabe
unsigned long long U = a.to_ullong();// idem
string s = a.to_string();            // binario

//Buscar el próximo bit encendido (libstdc++ extension)
size_t i = a._Find_first();  // índice del primer 1, o a.size() si no hay
for (; i < a.size(); i = a._Find_next(i)) {
  // usar i …
}

//Mini-ejemplos
//Intersección rápida de conjuntos
bitset<1000> A, B;
A.set(1); A.set(500);
B.set(500);
auto C = A & B;
if (C.any()) { /* hay intersección */ }

//“Mover” un conjunto (shift)
bitset<64> reach;
reach.set(0);
reach |= (reach << 1); // avanzar uno

//Contar coincidencias entre dos máscaras
int comunes = (A & B).count();
