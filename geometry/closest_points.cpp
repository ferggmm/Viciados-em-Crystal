/*(Par de puntos más cercanos en el plano mediante barrido por y con conjunto ordenado por x. Devuelve {p, q}.
Closest pair of points
Tiempo: O(n log n) Memoria: O(n)*/
pair<Pt, Pt> closestPairOfPoints(vector<Pt>& pts) {
  sort(all(pts), [&](Pt a, Pt b) { return le(a.y, b.y); });
  set<Pt> st;
  ld ans = INF;
  Pt p, q;
  int pos = 0;
  fore (i, 0, sz(pts)) {
    while (pos < i && geq(pts[i].y - pts[pos].y, ans)) st.erase(pts[pos++]);
    auto lo = st.lower_bound(Pt(pts[i].x - ans - EPS, -INF));
    auto hi = st.upper_bound(Pt(pts[i].x + ans + EPS, -INF));
    for (auto it = lo; it != hi; ++it) {
      ld d = (pts[i] - *it).length();
      if (le(d, ans))
        ans = d, p = pts[i], q = *it;
    }
    st.insert(pts[i]);
  }
  return {p, q};
}
// p y q son los dos puntos más cercanos    
vector<Pt> pts = {{0,0},{2,2},{1,1},{5,5}};
auto [p,q] = closestPairOfPoints(pts);

