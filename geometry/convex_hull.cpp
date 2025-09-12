/*Encuentra la envolvente convexa de un conjunto de puntos. Es el polígono convexo más pequeño que contiene a todos los puntos.
Problemas de geometría (cercar puntos, área mínima, perímetro mínimo), cálculo de diámetro de un conjunto (rotating calipers),intersección de convexos.
Complejidad: O(n log n) tiempo, O(n) memoria.*/
vector<Pt> convexHull(vector<Pt> pts) {
  vector<Pt> hull;
  sort(all(pts),
       [&](Pt a, Pt b) { return a.x == b.x ? a.y < b.y : a.x < b.x; });
  pts.erase(unique(all(pts)), pts.end());
  fore (i, 0, sz(pts)) {
    while (sz(hull) >= 2 && hull.back().dir(pts[i], hull[sz(hull) - 2]) < 0)
      hull.pop_back();
    hull.pb(pts[i]);
  }
  hull.pop_back();
  int k = sz(hull);
  fore (i, sz(pts), 0) {
    while (sz(hull) >= k + 2 && hull.back().dir(pts[i], hull[sz(hull) - 2]) < 0)
      hull.pop_back();
    hull.pb(pts[i]);
  }
  hull.pop_back();
  return hull;
}

vector<Pt> P = {{0,0},{2,0},{1,1},{0,2},{2,2}};
auto H = convexHull(P);
