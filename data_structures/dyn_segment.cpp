/*Segment tree dinámico que crea nodos on-demand para rangos gigantes (e.g. [0,10^{18}]).
Complejidad: update/query O(log ⁡rango), memoria proporcional a nodos visitados
Manejar actualizaciones y queries en coordenadas hasta 1e18.
Ejemplo: “Tienes Q=1e5 actualizaciones en coordenadas hasta 1e12, responde suma en intervalos”.*/
template<class T>
struct Dyn {
  int l, r;
  Dyn *left, *right;
  T val;

  Dyn(int l, int r) : l(l), r(r), left(0), right(0) {}

  void pull() {
    val = (left ? left->val : T()) + (right ? right->val : T());
  }

  template<class... Args>
  void update(int p, const Args&... args) {
    if (l == r) {
      val = T(args...);
      return;
    }
    int m = (l + r) >> 1;
    if (p <= m) {
      if (!left)
        left = new Dyn(l, m);
      left->update(p, args...);
    } else {
      if (!right)
        right = new Dyn(m + 1, r);
      right->update(p, args...);
    }
    pull();
  }

  T query(int ll, int rr) {
    if (rr < l || r < ll || r < l)
      return T();
    if (ll <= l && r <= rr)
      return val;
    int m = (l + r) >> 1;
    return (left ? left->query(ll, rr) : T()) +
           (right ? right->query(ll, rr) : T());
  }
};

auto rt = new Dyn<long long>(0, 1'000'000'000);
rt->update(123456789, 5LL);
cout << rt->query(0, 200000000) << "\n"; // 5
