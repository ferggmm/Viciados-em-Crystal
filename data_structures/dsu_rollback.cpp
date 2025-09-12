struct Dsu {
  vector<int> par, tot;
  stack<ii> mem;
  Dsu(int n = 1) : par(n + 1), tot(n + 1, 1) {
    iota(all(par), 0);
  }
  int find(int u) {
    return par[u] == u ? u : find(par[u]);
  }
  void unite(int u, int v) {
    u = find(u), v = find(v);
    if (u != v) {
      if (tot[u] < tot[v])
        swap(u, v);
      mem.emplace(u, v);
      tot[u] += tot[v];
      par[v] = u;
    } else {
      mem.emplace(-1, -1);
    }
  }

  void rollback() {
    auto [u, v] = mem.top();
    mem.pop();
    if (u != -1) {
      tot[u] -= tot[v];
      par[v] = v;
    }
  }
};
int main() {
  Dsu dsu(5);
  dsu.unite(1, 2);
  dsu.unite(3, 4);
  cout << "¿1 y 2 conectados? " << (dsu.find(1) == dsu.find(2)) << '\n'; // 1
  cout << "¿1 y 3 conectados? " << (dsu.find(1) == dsu.find(3)) << '\n'; // 0
  dsu.unite(1, 3);
  cout << "¿1 y 3 conectados después de unir? " << (dsu.find(1) == dsu.find(3)) << '\n'; // 1
  dsu.rollback(); // Deshace la unión 1-3
  cout << "¿1 y 3 conectados después de rollback? " << (dsu.find(1) == dsu.find(3)) << '\n'; // 0
  return 0;
}
