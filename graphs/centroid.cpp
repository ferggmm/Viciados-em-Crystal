/*Construye la descomposición en centroides de un árbol. Muy útil en problemas de caminos y divide & conquer en árboles.
Complejidad: O(nlog⁡n).
Memoria: O(n).
Dado un árbol, procesa q operaciones:
1 u: activar el nodo uuu (se vuelve “rojo”).
2 u: imprimir la distancia mínima desde u a cualquier nodo activo (si no hay, imprime −1).*/
int cdp[N], sz[N];
bitset<N> rem;

int dfsz(int u, int p = -1) {
  sz[u] = 1;
  for(int v : graph[u])
    if(v != p && !rem[v])
      sz[u] += dfsz(v, u);
  return sz[u];
}

int centroid(int u, int size, int p = -1) {
  for(int v : graph[u])
    if(v != p && !rem[v] && 2 * sz[v] > size)
      return centroid(v, size, u);
  return u;
}

void solve(int u, int p = -1) {
  cdp[u = centroid(u, dfsz(u))] = p;
  rem[u] = true;
  for(int v : graph[u])
    if(!rem[v])
      solve(v, u);
}

int main() {
  int n;cin>>n;
  for(int i=0;i<n-1;i++){int u,v;cin>>u>>v;graph[u].push_back(v);graph[v].push_back(u);}
  solve(1);
}
