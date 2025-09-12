/*Construir un segment tree de punteros pero sin new por nodo: usas un vector mem y guardas allí los nodos para ahorrar memoria/overhead.
Dado un arreglo de N números y Q queries de suma en rango y updates, responde las queries con memoria ajustada.
Ejemplo: “Suma en intervalos con N=1e5 y Q=1e5, pero restricciones de memoria”.
Complejidad: build O(n), query/update O(log⁡n).*/
struct Seg {
  int l, r;
  Seg *left, *right;
  int sum;

  template<class Arr>
  Seg(int l, int r, Arr& a, vector<Seg>& mem) : l(l), r(r), left(0), right(0) {
    if (l == r) {
      sum = a[l];
      return;
    }
    int m = (l + r) >> 1;
    mem.emplace_back(Seg(l, m, a, mem));
    left = &mem.back();
    mem.emplace_back(Seg(m + 1, r, a, mem));
    right = &mem.back();
    sum = left->sum + right->sum;
  }
};

vector<int> a = {1, 2, 3, 4, 5};
vector<Seg> mem;
mem.reserve(2 * n - 1);
Seg tree(0, a.size() - 1, a, mem);
