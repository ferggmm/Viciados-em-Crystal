/*Mantener unión de intervalos disjuntos con insert(l,r) y erase(l,r) (corta o fusiona como corresponda).
Complejidad: cada operación O(log⁡n+k) (navega set y fusiona)
Inserta intervalos [l,r] y elimina intervalos [l,r], siempre manteniendo la colección disjunta y simplificada.
Ejemplo: “Sistema de reservas de habitaciones donde los intervalos de ocupación deben fusionarse”.*/
template<class T>
struct DisjointIntervals {
  set<pair<T, T>> st;

  void insert(T l, T r) {
    auto it = st.lower_bound({l, -1});
    if (it != st.begin() && l <= prev(it)->s)
      l = (--it)->f;
    for (; it != st.end() && it->f <= r; st.erase(it++)) r = max(r, it->s);
    st.insert({l, r});
  }

  void erase(T l, T r) {
    auto it = st.lower_bound({l, -1});
    if (it != st.begin() && l <= prev(it)->s)
      --it;
    T mn = l, mx = r;
    for (; it != st.end() && it->f <= r; st.erase(it++))
      mn = min(mn, it->f), mx = max(mx, it->s);
    if (mn < l)
      st.insert({mn, l - 1});
    if (r < mx)
      st.insert({r + 1, mx});
  }
};

DisjointIntervals<int> S;
S.insert(3,7); S.insert(10,12); S.insert(6,11); // → [3,12]
S.erase(5,8); // → [3,4] ∪ [9,12]

