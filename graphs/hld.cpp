/*Heavy-Light Decomposition para descomponer paths en un árbol y permitir updates/queries en paths y subárboles con un Segment Tree/Fenwick.
Complejidad:
Build O(n)
Query/Update(\log^2 n).
Enunciado. Dado un árbol con valor aia_iai​ por nodo, atiende q operaciones:
1 u v x: sumar x a todos los nodos del camino u↔v.
2 u v : imprimir la suma en el camino u<->v.*/
int par[N], depth[N], sz[N], head[N], pos[N], who[N], timer = 0;

int dfs(int u) {
  sz[u] = 1, head[u] = 0;
  for(int& v : graph[u])
    if(v != par[u]) {
      par[v] = u;
      depth[v] = depth[u] + 1;
      sz[u] += dfs(v);
      if(graph[u][0] == par[u] || sz[v] > sz[graph[u][0]])
        swap(v, graph[u][0]);
    }
  return sz[u];
}

void hld(int u, int h) {
  head[u] = h, pos[u] = ++timer, who[timer] = u;
  for(int& v : graph[u])
    if(v != par[u])
      hld(v, v == graph[u][0] ? h : v);
}

template<bool OverNodes = false, class F>
void processPath(int u, int v, F f) {
  for(; head[u] != head[v]; v = par[head[v]]) {
    if(depth[head[u]] > depth[head[v]])
      swap(u, v);
    f(pos[head[v]], pos[v]);
  }
  if(depth[u] > depth[v])
    swap(u, v);
  if(u != v)
    f(pos[graph[u][0].v], pos[v]);
  if (OverNodes)
    f(pos[u], pos[u]); // include lca
}

void updatePath(int u, int v, lli z) {
  processPath(u, v, [&](int l, int r) { tree->update(l, r, z); });
}

lli queryPath(int u, int v) {
  lli sum = 0;
  processPath(u, v, [&](int l, int r) { sum += tree->query(l, r); });
  return sum;
}

int main() {
  int n; cin>>n;
  for(int i=0;i<n-1;i++){int u,v;cin>>u>>v;graph[u].push_back(v);graph[v].push_back(u);}
  dfs(1); hld(1,1);
  cout<<queryPath(2,5)<<"\n";
}
