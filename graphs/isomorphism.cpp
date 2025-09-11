/*Cálculo de hash aleatorio por DP para probar isomorfismo (o comparar subárboles). Asigna a cada subárbol un hash con probabilidad de colisión muy baja.
Complejidad: O(N) por DFS. Necesita RNG y mapa mp para randomizar pesos.
Dados dos árboles con nnn nodos cada uno, determina si son isomorfos (existe biyección entre nodos que preserva adyacencias). Permite rotar raíces libremente.
lli dp[N], h[N];*/
lli f(lli x) {
  // K * n <= 9e18
  static uniform_int_distribution<lli> uid(1, K);
  if(!mp.count(x))
    mp[x] = uid(rng);
  return mp[x];
}

lli hsh(int u, int p = -1) {
  dp[u] = h[u] = 0;
  for(auto& v : graph[u]) {
    if(v == p)
      continue;
    dp[u] += hsh(v, u);
  }
  return h[u] = f(dp[u]);
}

const int N = 200005;
vector<int> A[N], B[N];
int n = 6;

// --- Pega aquí tu hashing de árbol (mismo RNG/mp para ambos) ---
// Por ejemplo: hsh(root, parent) que devuelve un hash de subárbol.
// Asegúrate de usar la misma función f()/rng para los dos árboles.

int main() {
  auto addA=[&](int u,int v){ A[u].push_back(v); A[v].push_back(u); };
  auto addB=[&](int u,int v){ B[u].push_back(v); B[v].push_back(u); };
  // Árbol A
  addA(1,2); addA(2,3); addA(2,4); addA(4,5); addA(4,6);
  // Árbol B (isomorfo con orden distinto)
  addB(1,3); addB(3,2); addB(3,4); addB(4,5); addB(5,6);

  // Elige una raíz en cada árbol, calcula hash del árbol completo
  // (Si tu función hsh necesita root y parent=-1)
  ull hA = hsh(1, -1);  // usa A como grafo interno en tu hsh
  ull hB = hsh(1, -1);  // cambia tu hsh para usar B o haz una versión hshB

  cout << (hA==hB ? "YES" : "NO") << "\n";
  return 0;
}
