/*El Wavelet Tree es una estructura de datos compacta que permite responder queries de orden y conteo sobre subarreglos en O(log⁡MAX).
Con esta implementación puedes:
Encontrar el k-ésimo elemento en un rango [l,r].
Contar cuántos elementos en un rango [l,r] están dentro de [x,y].
Aplicaciones: estadísticas de orden (mediana, percentiles), conteo de frecuencias en subarreglos, problemas de queries offline.*/
struct Wav {
  int lo, hi;
  Wav *left, *right;
  vector<int> amt;

  template<class Iter>
  Wav(int lo, int hi, Iter& b, Iter& e)
      : lo(lo), hi(hi) { // array 1-indexed, check on reference (&)
    if (lo == hi || b == e)
      return;
    amt.reserve(e - b + 1);
    amt.pb(0);
    int mid = (lo + hi) >> 1;
    auto leq = [mid](auto x) { return x <= mid; };
    for (auto it = b; it != e; it++) amt.pb(amt.back() + leq(*it));
    auto p = stable_partition(b, e, leq);
    left = new Wav(lo, mid, b, p);
    right = new Wav(mid + 1, hi, p, e);
  }
  // kth value in [l, r]
  int kth(int l, int r, int k) {
    if (r < l)
      return 0;
    if (lo == hi)
      return lo;
    if (k <= amt[r] - amt[l - 1])
      return left->kth(amt[l - 1] + 1, amt[r], k);
    return right->kth(l - amt[l - 1], r - amt[r], k - amt[r] + amt[l - 1]);
  }
  // Count all values in [l, r] that are in range [x, y]
  int count(int l, int r, int x, int y) {
    if (r < l || y < x || y < lo || hi < x)
      return 0;
    if (x <= lo && hi <= y)
      return r - l + 1;
    return left->count(amt[l - 1] + 1, amt[r], x, y) +
           right->count(l - amt[l - 1], r - amt[r], x, y);
  }
};

int main() {
  vector<int> a = {0, 5, 1, 2, 6, 3, 7, 4}; // array 1-indexado (ignora a[0])
  auto b = a.begin() + 1, e = a.end();
  Wav wt(0, 7, b, e); // valores entre 0 y 7
  // 1) K-ésimo en [l,r]
  cout << wt.kth(2, 5, 2) << "\n"; // 2º más pequeño en [1,2,6,3] → 2
  // 2) Count en rango [x,y]
  cout << wt.count(2, 7, 2, 5) << "\n"; // cuántos ∈ [2,5] en [1,2,6,3,7,4] → 3
  return 0;
}
