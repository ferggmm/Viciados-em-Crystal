/*Para qué sirve: ordenar puntos por su proyección sobre la dirección de una línea l (útil para barridos 1D sobre un eje arbitrario o “ordenar por avance” sobre un vector).
Ordena puntos por proyección en la dirección l.v.
Requiere:
- struct Pt { long double x,y; long double dot(const Pt&) const; }
- struct Line { Pt p; Pt v; }  // punto y vector dirección*/
void sortAlongLine(vector<Pt>& pts, Line l) {
  sort(pts.begin(), pts.end(), [&](Pt a, Pt b) {
    return a.dot(l.v) < b.dot(l.v);
  });
}

Line l{{0,0}, {1,1}};     // dirección (1,1)
vector<Pt> P = {{0,2},{2,0},{1,1}};
sortAlongLine(P, l);      // ordena por proyección sobre (1,1)