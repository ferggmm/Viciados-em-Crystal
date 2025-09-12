/*Verifica si un punto está dentro de un polígono convexo en O(log n).
Queries rápidas de “point location” en convexos, geometría avanzada como intersección de convexos, problemas de seguridad/visibilidad en mapas convexos.
Complejidad: O(log n) tiempo, O(1) memoria.*/
bool contains(const vector<Pt>& a, Pt p) {
  int lo = 1, hi = sz(a) - 1;
  if (a[0].dir(a[lo], a[hi]) > 0)
    swap(lo, hi);
  if (p.dir(a[0], a[lo]) >= 0 || p.dir(a[0], a[hi]) <= 0)
    return false;
  while (abs(lo - hi) > 1) {
    int mid = (lo + hi) >> 1;
    (p.dir(a[0], a[mid]) > 0 ? hi : lo) = mid;
  }
  return p.dir(a[lo], a[hi]) < 0;
}

bool inside = contains(convex_poly, Pt{1,1});
