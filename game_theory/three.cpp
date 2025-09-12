/*Considera un juego donde dos jugadores eliminan palos de un montón.
Los jugadores se turnan para jugar, y el jugador que elimina el
último palo gana el juego. Un conjunto 𝑃 = { 𝑝 1 , 𝑝 2 , … , 𝑝 𝑘 }
P={p 1 ​ ,p 2 ​ ,…,p k ​ } determina los movimientos permitidos.
Por ejemplo, si 𝑃 = { 1 , 3 , 4 } P={1,3,4}, un jugador puede
eliminar 1, 3 o 4 palos. Tu tarea es determinar, para cada número
de palos 1 , 2 , … , 𝑛 1,2,…,n, si el primer jugador tiene una posición
ganadora o perdedora. Entrada La primera línea de entrada contiene dos
enteros n y k: el número de palos y el número de movimientos permitidos.
La siguiente línea contiene k enteros
𝑝 1 , 𝑝 2 , … , 𝑝 𝑘 p 1 ​ ,p 2 ​ ,…,p k ​ que describen los movimientos
permitidos. Todos los enteros son distintos, y uno de ellos es 1.
Salida Imprime una cadena que contenga n caracteres: W significa una
posición ganadora y L significa una posición perdedora.
Ejemplo Entrada: 10 3 1 3 4 Salida: WLWWWWLWLW*/
const lli MAXN = 1E6+16;
bool dp[MAXN];
int main () {
   lli n, k;
   cin >> n >> k;
   vi vsaltos(k);
   for(lli &i : vsaltos) cin >> i;
   dp[0] = false;
   for (lli i = 1; i <= n; i++) {
       dp[i] = false;
       for (lli j : vsaltos) {
           if(i-j < 0) continue;
           dp[i] |= (dp[i-j] == false);
       }
   }
   for(lli i = 1; i <= n; i++) {
       cout << (dp[i] ? 'W' : 'L');
   }
   cout << '\n';
}