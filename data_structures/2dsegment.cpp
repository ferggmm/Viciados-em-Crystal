const lli INF = 1e18;
// Segment tree dinámico unidimensional para máximos
struct Dyn {
  int l, r;                // intervalo actual del nodo
  lli mx = -INF;           // máximo en el intervalo
  Dyn *left, *right;       // hijos izquierdo y derecho
  // Constructor
  Dyn(int l, int r) : l(l), r(r), left(0), right(0) {}
  // Actualiza el valor del nodo basándose en sus hijos
  void pull() {
    mx = max(mx, (left ? left->mx : -INF));
    mx = max(mx, (right ? right->mx : -INF));
  }
  // Actualiza el valor en la posición p con v
  void update(int p, lli v) {
    if (l == r) {      // hoja
      mx = v;
      return;
    }
    int m = (l + r) >> 1;
    if (p <= m) {
      if (!left) left = new Dyn(l, m);
      left->update(p, v);
    } else {
      if (!right) right = new Dyn(m + 1, r);
      right->update(p, v);
    }
    pull();
  }
  // Consulta del máximo en el rango [ll, rr]
  lli qmax(int ll, int rr) {
    if (rr < l || r < ll || r < l) return -INF; // fuera del rango
    if (ll <= l && r <= rr) return mx;          // completamente dentro del rango
    // combinación de hijos
    return max((left ? left->qmax(ll, rr) : -INF),
               (right ? right->qmax(ll, rr) : -INF));
  }
};
// Segment tree 2D para máximos, usa árboles 1D en cada nodo
struct Seg2D {
  int x1, x2;              // intervalo de x representado
  Seg2D *left, *right;     // hijos izquierdo y derecho en x
  Dyn* tree;               // árbol 1D en el eje y
  // Constructor del árbol 2D
  Seg2D(int x1, int x2, int y1, int y2)
      : x1(x1), x2(x2), tree(0), left(0), right(0) {
    tree = new Dyn(y1, y2); // crea árbol 1D en y

    if (x1 == x2) return;   // hoja en x
    int m = (x1 + x2) >> 1;
    left = new Seg2D(x1, m, y1, y2);
    right = new Seg2D(m + 1, x2, y1, y2);
  }
  // Refuerza el valor en la coordenada y del árbol actual
  void pull(int y, lli v) {
    tree->update(y, max(v, tree->qmax(y, y)));
  }
  // Actualiza la posición (x, y) con el valor v
  void update(int x, int y, lli v) {
    if (x1 == x2) {
      tree->update(y, v);
      return;
    }
    int m = (x1 + x2) >> 1;
    if (x <= m) left->update(x, y, v);
    else right->update(x, y, v);
    pull(y, v); // actualiza el nodo actual usando hijos
  }
  // Consulta del máximo en un subrectángulo [xx1, xx2] × [yy1, yy2]
  lli qmax(int xx1, int xx2, int yy1, int yy2) {
    if (xx2 < x1 || x2 < xx1) return -INF; // fuera del rango en x
    if (xx1 <= x1 && x2 <= xx2) return tree->qmax(yy1, yy2); // completamente dentro
    // combinación de hijos
    return max(left->qmax(xx1, xx2, yy1, yy2), right->qmax(xx1, xx2, yy1, yy2));
  }
};

int main() {
  // Se crea un árbol para coordenadas x=[1,4], y=[1,4]
  Seg2D* seg = new Seg2D(1, 4, 1, 4);
  // Insertamos valores en algunas posiciones
  seg->update(2, 3, 10);  // posición (2,3) = 10
  seg->update(1, 1, 7);   // posición (1,1) = 7
  seg->update(4, 4, 5);   // posición (4,4) = 5
  // Consultas de máximos en regiones rectangulares
  cout << seg->qmax(1, 3, 1, 3) << '\n'; // 10
  cout << seg->qmax(1, 1, 1, 1) << '\n'; // 7
  cout << seg->qmax(3, 4, 3, 4) << '\n'; // 5

  return 0;
}
