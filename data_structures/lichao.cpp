/*Conjunto de líneas y queries de máximo/mínimo.
Statement típico: Dado un conjunto de funciones lineales y=mx+c y un conjunto de valores xxx, responde el valor máximo (o mínimo) de yyy en esos puntos.
Ejemplo: “Tienes N costos lineales por día y Q consultas de día; contesta el costo mínimo en cada día”.*/
struct LiChao {
  struct Fun {
    lli m = 0, c = -INF;
    lli operator()(lli x) const {
      return m * x + c;
    }
  } f;

  lli l, r;
  LiChao *left, *right;
  LiChao(lli l, lli r, Fun f) : l(l), r(r), f(f), left(0), right(0) {}

  void add(Fun& g) {
    lli m = (l + r) >> 1;
    bool bl = g(l) > f(l), bm = g(m) > f(m);
    if (bm)
      swap(f, g);
    if (l == r)
      return;
    if (bl != bm)
      left ? left->add(g) : void(left = new LiChao(l, m, g));
    else
      right ? right->add(g) : void(right = new LiChao(m + 1, r, g));
  }

  lli query(lli x) {
    if (l == r)
      return f(x);
    lli m = (l + r) >> 1;
    if (x <= m)
      return max(f(x), left ? left->query(x) : -INF);
    return max(f(x), right ? right->query(x) : -INF);
  }
};

LiChao::Fun f1{2, 1}, f2{-1, 10};
LiChao cht(-1'000'000, 1'000'000, LiChao::Fun{0, -LLONG_MAX/4});
cht.add(f1); cht.add(f2);
cout << cht.query(3) << "\n";

