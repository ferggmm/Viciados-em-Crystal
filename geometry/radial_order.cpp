/*Para qué sirve: ordenar puntos por ángulo alrededor de un centro c (recorrido polar CCW, empezando sobre el eje +x). Ideal para envolvente, barridos angulares, etc.
Ordena puntos por ángulo alrededor del centro c (CCW).
Requiere:
- struct Pt { long double x,y; Pt operator-(const Pt&) const; }*/
struct Radial {
  Pt c;
  Radial(Pt c) : c(c) {}
  int cuad(Pt p) const {
    if (p.x > 0 && p.y >= 0) return 0;
    if (p.x <= 0 && p.y > 0) return 1;
    if (p.x < 0 && p.y <= 0) return 2;
    if (p.x >= 0 && p.y < 0) return 3;
    return -1;
  }
  bool operator()(Pt a, Pt b) const {
    Pt p = a - c, q = b - c;
    if (cuad(p) == cuad(q)) return p.y * q.x < p.x * q.y; // cross>0 ⇒ p antes que q
    return cuad(p) < cuad(q);
  }
};

vector<Pt> P = {{1,0},{0,1},{-1,0},{0,-1}};
Pt centro = {0,0};
sort(P.begin(), P.end(), Radial(centro)); // queda en orden angular CCW
