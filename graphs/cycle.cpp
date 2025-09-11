/*Detecta si un grafo dirigido tiene ciclo con DFS y marcas de visitado (3 estados).
Complejidad: O(V+E).
Enunciado. Dado un grafo dirigido, determina si existe un ciclo. Si existe, imprime YES (y opcionalmente el ciclo); si no, NO*/
bool cycle(int u) {
  vis[u] = 1;
  for(int v : graph[u]) {
    if(vis[v] == 1)
      return true;
    if(!vis[v] && cycle(v))
      return true;
  }
  vis[u] = 2;
  return false;
}

int main() {
  int n,m;cin>>n>>m;
  for(int i=0;i<m;i++){int u,v;cin>>u>>v;graph[u].push_back(v);}
  for(int i=1;i<=n;i++) if(!vis[i]) if(cycle(i)){cout<<"Cycle\n"; break;}
}
