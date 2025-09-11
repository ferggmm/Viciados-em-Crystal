/*Combina Euler Tour, Heavy-Light Decomposition y LCA en una sola estructura. Permite queries en paths y subárboles, y obtener LCA.
 Complejidad:
Build O(n)
Query/Update O(log^2 n))
Enunciado. Dado un árbol con valores en nodos, procesa qqq operaciones mixtas:
1 u v : imprimir LCA(u,v)
2 u v : imprimir la suma de valores en el camino u<->v
3 u x : sumar x a todo el subárbol de uuu.*/
int par[N], nxt[N], depth[N], sz[N];
int tin[N], tout[N], who[N], timer = 0;

int dfs(int u) {
  sz[u] = 1;
  for(auto& v : graph[u])
    if(v != par[u]) {
      par[v] = u;
      depth[v] = depth[u] + 1;
      sz[u] += dfs(v);
      if (graph[u][0] == par[u] || sz[v] > sz[graph[u][0]])
        swap(v, graph[u][0]);
    }
  return sz[u];
}

void hld(int u) {
  tin[u] = ++timer, who[timer] = u;
  for(auto& v : graph[u])
    if(v != par[u]) {
      nxt[v] = (v == graph[u][0] ? nxt[u] : v);
      hld(v);
    }
  tout[u] = timer;
}

template<bool OverEdges = 0, class F>
void processPath(int u, int v, F f) {
  for(; nxt[u] != nxt[v]; u = par[nxt[u]]) {
    if(depth[nxt[u]] < depth[nxt[v]])
      swap(u, v);
    f(tin[nxt[u]], tin[u]);
  }
  if (depth[u] < depth[v])
    swap(u, v);
  f(tin[v] + OverEdges, tin[u]);
}

int lca(int u, int v) {
  int last = -1;
  processPath(u, v, [&](int l, int r) { last = who[l]; });
  return last;
}

void updatePath(int u, int v, lli z) {
  processPath(u, v, [&](int l, int r) { tree->update(l, r, z); });
}

void updateSubtree(int u, lli z) {
  tree->update(tin[u], tout[u], z);
}

lli queryPath(int u, int v) {
  lli sum = 0;
  processPath(u, v, [&](int l, int r) { sum += tree->query(l, r); });
  return sum;
}

lli queryPathWithOrder(int u, int v, int x) {
  int _lca = lca(u, v);
  assert(_lca != -1);

  vector<pair<int, int>> firstHalf, secondHalf, ranges;
  processPath(
      u, _lca, [&](int l, int r) { firstHalf.push_back(make_pair(r, l)); });

  processPath(_lca, v, [&](int l, int r) {
    l += tin[_lca] == l;
    if(l <= r) {
      secondHalf.push_back(make_pair(l, r));
    }
  });
  reverse(all(secondHalf));
  ranges = firstHalf;
  ranges.insert(end(ranges), begin(secondHalf), end(secondHalf));

  int who = -1;
  for(auto [begin, end] : ranges) {
    // if begin <= end: left to right, aka. normal
    // if begin > end: right to left,
    // e.g. begin = 3, end = 1
    // order must go 3, 2, 1
    if((who = tree->solve(begin, end, x)) != -1) {
      // e.g. first node in the path(u, v) with value less than or equal to x
      break;
    }
  }
  return who;
}

lli querySubtree(int u) {
  return tree->query(tin[u], tout[u]);
}

vector<int> g[N];
// Variables típicas que aparecen en tu .cpp (ajusta nombres si difieren):
extern int par[N], nxt[N], depth[N], sz[N];
extern int tin[N], tout[N], who[N], timer;
// Funciones que tu archivo expone (ajusta si cambian firmas):
int dfs(int u, int p = -1);           // llena par/depth/sz y tin/tout/who si hace el tour
void hld(int u, int h = -1);          // descomposición heavy-light (setea chains/pos/nxt)
int lca(int u, int v);                // lowest common ancestor
long long queryPath(int u, int v);    // suma (o la operación que implementaste) en el camino
void updatePath(int u, int v, long long x); // suma x en el camino
long long querySubtree(int u);        // suma (u-subtree) usando [tin..tout]
// Si tu .cpp depende de un segtree/fenwick para valores por nodo,
// asegúrate de tenerlo incluido/pegado arriba.
int main() {
  int n, q;
  cin >> n >> q;
  vector<long long> a(n + 1);
  for(int i = 1; i <= n; ++i) cin >> a[i];
  for(int i = 0; i < n - 1; ++i) {
    int u, v; cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  }
  // 1) DFS base (padres, tamaños, depth, y si aplica, tin/tout/who)
  dfs(1, -1);
  // 2) HLD
  hld(1, 1);
  // 3) Construir la estructura sobre el arreglo linealizado (si aplica):
  //    Por ejemplo, si tienes un segtree que usa who[tin[u]] como índice:
  //    buildSegtree(who[], a[])  <-- según tu implementación
  //    (O un Fenwick sobre la base de Euler/HLD.)
  // 4) Procesar queries mixtas:
  // Formato de ejemplo:
  //   1 u v    -> LCA(u,v)
  //   2 u v    -> Query suma en camino u-v
  //   3 u x    -> Sumar x al subárbol de u
  // (Ajusta los tipos según lo que implementaste.)
  while(q--) {
    int t; cin >> t;
    if(t == 1) {
      int u, v; cin >> u >> v;
      cout << lca(u, v) << "\n";
    } else if(t == 2) {
      int u, v; cin >> u >> v;
      cout << queryPath(u, v) << "\n";
    } else if(t == 3) {
      int u; long long x; cin >> u >> x;
      // Si tu `updatePath` actualiza caminos, y quieres subárbol:
      //   usa el rango [tin[u], tout[u]] en tu segtree/fenwick interno.
      // Si expusiste `updateSubtree(u,x)`, llama eso directamente.
      // Aquí, ejemplo genérico si tienes un seg/fenwick sobre Euler:
      // rangeUpdate(tin[u], tout[u], x);
      (void)u; (void)x; // quita esto y llama a tu función real
    }
  }
  return 0;
}
