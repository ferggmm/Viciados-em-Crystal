/*Maneja queries online de conectividad dinámica (add/remove edges y queries de conectividad) con DSU rollback + divide & conquer en tiempo.
Complejidad: O((Qlog⁡Q)α(n)).
Memoria: O(Q+n)
Maneja una secuencia de qqq operaciones en un grafo:
+ u v: agrega la arista (u,v)
- u v: elimina la arista (u,v)
? u v: responde si u y v están conectados actualmente.*/
struct DynamicConnectivity {
  struct Query {
    int op, u, v, at;
  };

  Dsu dsu; // with rollback
  vector<Query> queries;
  map<ii, int> mp;
  int timer = -1;

  DynamicConnectivity(int n = 0) : dsu(n) {}

  void add(int u, int v) {
    mp[minmax(u, v)] = ++timer;
    queries.pb({'+', u, v, INT_MAX});
  }

  void rem(int u, int v) {
    int in = mp[minmax(u, v)];
    queries.pb({'-', u, v, in});
    queries[in].at = ++timer;
    mp.erase(minmax(u, v));
  }

  void query() {
    queries.push_back({'?', -1, -1, ++timer});
  }

  void solve(int l, int r) {
    if(l == r) {
      if(queries[l].op == '?') // solve the query here
        return;
    }
    int m = (l + r) >> 1;
    int before = sz(dsu.mem);
    for(int i = m + 1; i <= r; i++) {
      Query& q = queries[i];
      if(q.op == '-' && q.at < l)
        dsu.unite(q.u, q.v);
    }

    solve(l, m);
    while(sz(dsu.mem) > before) dsu.rollback();

    for(int i = l; i <= m; i++) {
      Query& q = queries[i];
      if(q.op == '+' && q.at > r)
        dsu.unite(q.u, q.v);
    }
    solve(m + 1, r);
    while (sz(dsu.mem) > before) dsu.rollback();
  }
};
// Si compilas por separado, declara extern y enlaza con tu .cpp.
// Aquí asumo la interfaz referida en tu archivo:
//   struct DynamicConnectivity {
//     struct Query{int op,u,v,at;};  // op: +, -, ?
//     vector<Query> queries;
//     vector<string> out;            // <- respuestas "YES"/"NO" (ajusta si usas bool/int)
//     int timer;                     // índice temporal interno (0..Q-1)
//     void add(int u,int v);
//     void rem(int u,int v);
//     void query(int u,int v);       // o query() sin args, ajusta abajo
//     void solve(int l,int r);
//   };
extern struct DynamicConnectivity {
  struct Query{int op,u,v,at;};
  vector<Query> queries;
  vector<string> out;
  int timer;
  void add(int u,int v);
  void rem(int u,int v);
  void query(int u,int v); // si tu versión es query() sin args, cambia la firma y la llamada
  void solve(int l,int r);
} dc;

int main() {
  int n, q;
  if (!(cin >> n >> q)) return 0;
  // Cargar operaciones
  // Formato esperado:
  //   + u v  (agrega arista)
  //   - u v  (elimina esa arista)
  //   ? u v  (pregunta conectividad u-v)
  for(int i = 0; i < q; ++i) {
    char op; int u, v; cin >> op >> u >> v;
    if(op == '+') dc.add(u, v);
    else if(op == '-') dc.rem(u, v);
    else if(op == '?') dc.query(u, v); // si tu query() no recibe (u,v), guarda (u,v) adentro del struct
  }
  // Ejecutar el divide & conquer sobre el rango completo de tiempo
  dc.solve(0, /*r=*/q-1);
  // Imprimir respuestas en orden
  for(auto &s : dc.out) cout << s << "\n";
  return 0;
}
