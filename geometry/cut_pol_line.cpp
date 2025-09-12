/*Corta un polígono con una línea infinita y devuelve el lado a la izquierda de esa línea.
Iintersección de semiplanos (half-plane intersection), recorte de polígonos (clipping en gráficos), geometría computacional para calcular intersecciones complejas.
Complejidad: O(n) tiempo, O(n) memoria.*/
vector<Pt> cut(const vector<Pt>& pts, Line l) {
  vector<Pt> ans;
  int n = sz(pts);
  fore (i, 0, n) {
    int j = (i + 1) % n;
    if (geq(l.v.cross(pts[i] - l.a), 0)) // left
      ans.pb(pts[i]);
    Seg s(pts[i], pts[j]);
    if (l.intersects(s) == 1) {
      Pt p = l.intersection(s);
      if (p != pts[i] && p != pts[j])
        ans.pb(p);
    }
  }
  return ans;
}

vector<Pt> poly = {{0,0},{4,0},{4,4},{0,4}};
Line L({0,0},{1,0});
auto leftPart = cut(poly, L);
