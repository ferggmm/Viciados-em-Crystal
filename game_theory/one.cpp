/*Hay un montón de n monedas y dos jugadores que se turnan para jugar. En cada turno,
un jugador elige un montón y lo divide en dos montones no vacíos que tengan un número
diferente de monedas. El jugador que realiza el último movimiento gana el juego.
Tu tarea es determinar quién gana si ambos jugadores juegan de manera óptima.
Entrada La primera línea de entrada contiene un número entero t: el número de pruebas.
Después de esto, hay t líneas que describen las pruebas. Cada línea contiene un número
entero n: el número de monedas en el montón inicial. Salida Para cada caso de prueba, imprime
"first" si el primer jugador gana el juego y "second" si el segundo jugador gana el
juego.
Ejemplo Entrada: 3 6 7 8 Salida: first second first*/

const lli MAXN = 1E6+16, CALC = 2E3;
lli g[MAXN];
lli mex (vi ve) {
   sort(ve.begin(), ve.end());
   ve.resize(unique(ve.begin(), ve.end()) - ve.begin());
   lli j = 0;
   while(j < ve.size() && ve[j] == j) j++;
   return j;
}

void tc() {
   ll n;
   cin >> n;
   cout << (g[n] == 0 ? "second" : "first") << '\n';
}

int main () {
   g[0] = 0;
   for(lli i = 1; i <= CALC; i++) {
       vi gtrans = {};
       for(lli j = 1; 2*j < i; j++) {
           gtrans.push_back(g[j] ^ g[i-j]);
       }
       g[i] = mex(gtrans);
   }
   // resulta que para números relativamente grandes, siempre son estados ganadores:
   fill(g+CALC, g+MAXN, 1); // 1 es ganador
   // for(lli i = 1300; i <= CALC; i++) { // (pueden aumentar el CALC a otro numero mas grande)
   //     cerr << g[i] << ' ';
   //     assert(g[i] >= 1);
   // }
   lli T; cin >> T; while(T--) { tc(); }
   return 0;
}
