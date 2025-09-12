/*Estructura de datos que implementa un deque (doble cola) con agregación de rango en O(1).
Se puede hacer push_front, push_back, pop_front, pop_back y preguntar el acumulado (query) sobre
todos los elementos usando una función asociativa fff (como min, max, gcd, suma, etc.).*/
template <class T, class F = function<T(const T&, const T&)>>
struct FoldableDeque {
  vector<T> l, r, pref, suf;
  F f;

  FoldableDeque(const F& f) : f(f) {}
  FoldableDeque(const vector<T>& v, const F& f) : f(f) {
    build(v);
  }

  T query() {
    T ans = pref.size() ? pref.back() : T();
    return suf.empty() ? ans : f(ans, suf.back());
  }

  void build(vector<T> v) {
    l = r = pref = suf = {};
    int n = v.size();
    for (int i = n / 2; i < n; ++i) push_back(v[i]);
    for (int i = n / 2; i--;) push_front(v[i]);
  }

  void push_front(T a) {
    l.push_back(a);
    pref.push_back(pref.empty() ? a : f(a, pref.back()));
  }

  void push_back(T a) {
    r.push_back(a);
    suf.push_back(suf.empty() ? a : f(a, suf.back()));
  }

  void pop_front() {
    if (l.empty())
      build({begin(r) + 1, end(r)});
    else
      l.pop_back(), pref.pop_back();
  }

  void pop_back() {
    if (r.empty())
      build({rbegin(l), rend(l) - 1});
    else
      r.pop_back(), suf.pop_back();
  }
};

int main() { // Deque que mantiene el mínimo
  FoldableDeque<int> dq([](int a, int b){ return min(a,b); });
  dq.push_back(5);
  dq.push_back(3);
  dq.push_front(7);
  cout << dq.query() << "\n"; // min(7,5,3) = 3
  dq.pop_front();             // elimina el 7
  cout << dq.query() << "\n"; // min(5,3) = 3
  dq.pop_back();              // elimina el 3
  cout << dq.query() << "\n"; // 5
  return 0;
}

