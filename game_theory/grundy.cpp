/*Grundy numbers (Sprague–Grundy) con MEX
- Dado un juego imparcial definido por N y un conjunto de jugadas posibles `moves`
  (quitar x piedras, mover x posiciones, etc.), el Grundy(n) es:
    Grundy(n) = mex{ Grundy(n - m) | m en moves, n - m >= 0 }
- Estado perdedor ↔ Grundy(n) = 0.
- Para juegos compuestos (varios montones), el ganador es:
    XOR de todos los Grundy(ni) ≠ 0  → gana el primer jugador.
Complejidad: O(N * |moves|) con memo.*/

int N;                      // tamaño máximo del estado (capacidad)
vector<int> moves;          // jugadas posibles (positivas)
vector<int> memo;           // memo[n] = Grundy(n), -1 = no calculado

int mex_bitset(const vector<int>& vals) {
    // vals contiene Grundy alcanzables; usamos bitset/boolean array
    int mx = 0;
    for(int v : vals) if (v > mx) mx = v;
    vector<char> seen(mx + 2, 0);  // +2 por seguridad
    for(int v : vals) if (v >= 0 && v < (int)seen.size()) seen[v] = 1;
    int x = 0;
    while(x < (int)seen.size() && seen[x]) ++x;
    return x;
}

int grundy(int n) {
    if (n < 0) return -1;          // inválido (no se usa)
    int& g = memo[n];
    if (g != -1) return g;
    if (n == 0) return g = 0;

    vector<int> reach;
    reach.reserve(moves.size());
    for (int m : moves) if (n - m >= 0) reach.push_back(grundy(n - m));
    return g = mex_bitset(reach);
}

N = 100000;
moves = {2, 5, 7};               // ejemplo de jugadas
memo.assign(N + 1, -1);
int g = grundy(37);
cout << (g == 0 ? "PERDEDOR\n" : "GANADOR\n");
Varios montones:
vector<int> piles = {10, 7, 4};
int xr = 0;
for (int x : piles) xr ^= grundy(x);
cout << (xr ? "Gana el primero\n" : "Gana el segundo\n");

vector<bool> res(50005,false);
int main(){
	int n,cont=0;
	cin>>n;
	int takes=1;
	bool flag=true;
	int turn=1;
	for(int i=1; i<5027; i+= takes){
    	flag=!flag;
    	if(turn%2==0)takes++;
    	for(int j=0;j<takes;j++){
            res[i+j]=flag;
    	}
    	turn++;
	}
	if(res[n])cout<<"John"<<ENDL;
	else cout<<"Jane"<<ENDL;
}
