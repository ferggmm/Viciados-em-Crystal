/*Verifica si un punto está dentro, fuera o en el borde de un polígono cualquiera (convexo o no) usando ray casting.
Complejidad: O(n) tiempo, O(1) memoria.*/
int contains(const vector<Pt>& pts, Pt p) {
  int rays = 0, n = sz(pts);
  fore (i, 0, n) {
    Pt a = pts[i], b = pts[(i + 1) % n];
    if (ge(a.y, b.y))
      swap(a, b);
    if (Seg(a, b).contains(p))
      return ON;
    if (geq(p.y, a.y) && le(p.y, b.y) && ge((b - a).cross(p - a), 0))
      rays++;
  }
  return rays % 2 ? IN : OUT;
}

int pos = contains(poly, Pt{2,2}); // IN / OUT / ON