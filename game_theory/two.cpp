/*Hay n montones de palos y dos jugadores que se turnan para jugar.
En cada turno, un jugador elige un montón no vacío y elimina
cualquier cantidad de palos. El jugador que elimina el último
palo gana el juego. Tu tarea es determinar quién gana si ambos
jugadores juegan de manera óptima. Entrada La primera línea de
entrada contiene un número entero t: el número de pruebas. Después,
se describen t casos de prueba: La primera línea contiene un número
entero n: el número de montones. La siguiente línea contiene n
enteros 𝑥 1 , 𝑥 2 , … , 𝑥 𝑛 x 1 ​ ,x 2 ​ ,…,x n ​ : el número de
palos en cada montón. Salida Para cada caso de prueba, imprime
"first" si el primer jugador gana el juego y "second" si el segundo
jugador gana el juego.
Ejemplo Entrada: 3 4 5 7 2 5 2 4 1 3 3 5 6 Salida: first first second*/
void tc () {
   lli n;
   cin >> n;
   vi ve(n);
   for (lli &i : ve) cin >> i;
   lli acc = 0;
   for (lli i : ve) acc ^= i;
   cout << (acc == 0 ? "second" : "first") << '\n';
}

int main () {
   lli T; cin >> T; while (T--) { tc(); }
   return 0;
}
