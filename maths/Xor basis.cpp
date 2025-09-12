/*Xor basis
 Mantiene una base lineal XOR sobre F2\mathbb{F}_2F2​ de vectores de DDD bits (usando bitset<D>).
 Con esto puedes:
Saber si un valor xxx se puede representar como XOR de elementos insertados (membership), recuperar qué elementos (por índices de inserción) forman un xxx dado (recover), enumerar el k-ésimo valor alcanzable por la base (según el orden interno) con operator[], calcular rango, construir máximos/mínimos XOR, etc. (a partir de la base).*/

template <int D>
struct XorBasis {
  using Num = bitset<D>;
  array<Num, D> basis, keep;
  vector<int> from;
  int n = 0, id = -1;

  XorBasis() : from(D, -1) {
    basis.fill(0);
  }

  bool insert(Num x) {
    ++id;
    Num k;
    fore (i, D, 0)
      if (x[i]) {
        if (!basis[i].any()) {
          k[i] = 1, from[i] = id, keep[i] = k;
          basis[i] = x, n++;
          return 1;
        }
        x ^= basis[i], k ^= keep[i];
      }
    return 0;
  }

  optional<Num> find(Num x) {
    // is x in xor-basis set?
    // v ^ (v ^ x) = x
    Num v;
    fore (i, D, 0)
      if (x[i]) {
        if (!basis[i].any())
          return nullopt;
        x ^= basis[i];
        v[i] = 1;
      }
    return optional(v);
  }

  optional<vector<int>> recover(Num x) {
    auto v = find(x);
    if (!v)
      return nullopt;
    Num t;
    fore (i, D, 0)
      if (v.value()[i])
        t ^= keep[i];
    vector<int> ans;
    for (int i = t._Find_first(); i < D; i = t._Find_next(i)) ans.pb(from[i]);


    return ans;
  }

  optional<Num> operator[](lli k) {
    lli tot = (1LL << n);
    if (k > tot)
      return nullopt;
    Num v = 0;
    fore (i, D, 0)
      if (basis[i]) {
        lli low = tot / 2;
        if ((low < k && v[i] == 0) || (low >= k && v[i]))
          v ^= basis[i];
        if (low < k)
          k -= low;
        tot /= 2;
      }
    return optional(v);
  }
};

// Helper: construir bitset<D> desde un entero
template<int D>
bitset<D> num_from_uint64(uint64_t v) {
  bitset<D> b;
  for (int i = 0; i < D; ++i) if (v & (1ull<<i)) b.set(i);
  return b;
}

int main() {
  const int D = 8;         // 8 bits en este ejemplo
  XorBasis<D> xb;
  // Insertar vectores (por ejemplo, 5, 10 y 3)
  xb.insert(num_from_uint64<D>(5));   // 00000101
  xb.insert(num_from_uint64<D>(10));  // 00001010
  xb.insert(num_from_uint64<D>(3));   // 00000011
  // 1) ¿Se puede representar q como XOR de los insertados?
  auto q = num_from_uint64<D>(5 ^ 10); // 00001111
  auto witness = xb.find(q);
  cout << (witness ? "Representable\n" : "No representable\n");
  // 2) Recuperar los índices de inserción que generan q
  if (auto ids = xb.recover(q)) {
    cout << "IDs que xorean a q: ";
    for (int id : *ids) cout << id << " ";
    cout << "\n";
  }
  // 3) k-ésimo valor alcanzable por la base (k en [1 .. 2^rank])
  ll k = 3;
  if (auto kth = xb[k]) {
    // convertir bitset a entero para imprimir
    unsigned v = 0;
    for (int i = 0; i < D; ++i) if (kth->test(i)) v |= (1u<<i);
    cout << "k-esimo valor (k=" << k << "): " << v << "\n";
  } else {
    cout << "k fuera de rango\n";
  }
  return 0;
}