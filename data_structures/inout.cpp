/*“Aplanar” un árbol con DFS para convertir consulta en subárbol en un rango [tin[u],tout[u]]. Útil para aplicar estructuras 1D sobre árboles (Fenwick, segtree, Mo sobre árboles, etc.).
Complejidad: DFS O(n); luego cada add/rem según tu DS. 
Dado un árbol con N nodos y Q queries sobre subárboles (como suma o frecuencia), transforma a intervalos sobre el Euler tour.
Ejemplo: “Para cada query sobre nodo u, responde la suma de valores en su subárbol”.*/
vector<int> in[N], out[N];
vector<Query> queries;
fore (x, 0, N) {
  for (int i : in[x]) add(queries[i]);
  // solve
  for (int i : out[x]) rem(queries[i]);
}
/*
PROBLEMA (In-Out Trick + Fenwick):
Dado un árbol enraizado de N nodos (1..N). Cada nodo u tiene un valor inicial val[u].
Debes procesar Q operaciones de dos tipos:
  1 u x   ->  asigna val[u] = x
  2 u     ->  imprime la suma de valores en el subárbol de u
ENTRADA:
- N Q
- val[1..N]
- N-1 aristas (u v) del árbol (no dirigido). La raíz será el nodo 1 (o cualquiera; se fija a 1).
- Q líneas con queries del tipo anterior.
SALIDA:
- Para cada query de tipo 2 u, imprime en su propia línea la suma en el subárbol de u.
IDEA:
- Hacer DFS para obtener tiempos de entrada tin[u] y salida tout[u] en un Euler tour.
- Aplanar el árbol: el subárbol de u es el rango [tin[u], tout[u]] en el arreglo "flat".
- Mantener un Fenwick (BIT) sobre "flat" para:
    * update puntual en la posición tin[u] (cuando cambia val[u])
    * query de rango [tin[u], tout[u]] para suma de subárbol
COMPLEJIDAD:
- DFS: O(N)
- Cada update / query: O(log N)
- Memoria: O(N)
*/
struct Fenwick {
    int n;
    vector<long long> bit;
    Fenwick() {}
    Fenwick(int n): n(n), bit(n+1, 0) {}
    void add(int i, long long delta) {        // suma delta en i (1-indexed)
        for (; i <= n; i += i & -i) bit[i] += delta;
    }
    long long sumPrefix(int i) const {         // suma [1..i]
        long long s = 0;
        for (; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
    long long sumRange(int l, int r) const {   // suma [l..r]
        if (l > r) return 0;
        return sumPrefix(r) - sumPrefix(l-1);
    }
};

int main() {
    int N, Q;
    if (!(cin >> N >> Q)) return 0;

    vector<long long> val(N+1);
    for (int i = 1; i <= N; ++i) cin >> val[i];

    vector<vector<int>> g(N+1);
    for (int i = 0; i < N-1; ++i) {
        int u, v; cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    // Euler tour (In-Out)
    vector<int> tin(N+1), tout(N+1), euler_order(N+1);
    int timer = 0;
    // Si la raíz no se especifica, usamos 1:
    int root = 1;
    // DFS iterativo para evitar recursion-limit (puedes usar recursión si prefieres)
    {
        vector<int> st; st.reserve(2*N);
        vector<int> it(N+1, 0), parent(N+1, 0);
        st.push_back(root);
        parent[root] = 0;
        while (!st.empty()) {
            int u = st.back();
            if (it[u] == 0) {
                tin[u] = ++timer;
                euler_order[timer] = u;
            }
            if (it[u] < (int)g[u].size()) {
                int v = g[u][it[u]++];
                if (v == parent[u]) continue;
                parent[v] = u;
                st.push_back(v);
            } else {
                tout[u] = timer;
                st.pop_back();
            }
        }
    }
    // Construir Fenwick con los valores aplanados
    Fenwick fw(N);
    for (int t = 1; t <= N; ++t) {
        int u = euler_order[t];
        fw.add(t, val[u]); // coloca val[u] en su posición tin[u]=t
    }
    // Manejar queries
    while (Q--) {
        int type; cin >> type;
        if (type == 1) {
            int u; long long x; cin >> u >> x;
            // update: val[u] = x  => delta en tin[u]
            long long delta = x - val[u];
            val[u] = x;
            fw.add(tin[u], delta);
        } else {
            int u; cin >> u;
            // query subárbol: suma en [tin[u], tout[u]]
            cout << fw.sumRange(tin[u], tout[u]) << "\n";
        }
    }
    return 0;
}
