/*Determina si un polígono es convexo revisando los giros en cada esquina.
Validar polígonos antes de aplicar algoritmos que requieren convexidad, geometría de envolventes, optimización de queries en convexos.
Complejidad: O(n) tiempo, O(1) memoria.*/
bool isConvex(const vector<Pt>& pts) {
  int n = sz(pts);
  bool pos = 0, neg = 0;
  fore (i, 0, n) {
    Pt a = pts[(i + 1) % n] - pts[i];
    Pt b = pts[(i + 2) % n] - pts[(i + 1) % n];
    int dir = sgn(a.cross(b));
    if (dir > 0)
      pos = 1;
    if (dir < 0)
      neg = 1;
  }
  return !(pos && neg);
}

cout << (isConvex(poly) ? "convexo" : "no convexo") << "\n";
