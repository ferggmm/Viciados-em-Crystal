/*Tipo Line (línea infinita) con utilidades típicas: projection(p) (pie de perpendicular), reflection(p) (espejo de p respecto a la línea), intersecciones, etc.*/
struct Line {
  Pt a, b, v;
  Line() {}
  Line(Pt a, Pt b) : a(a), b(b), v(b - a) {}
  Line(ld x1, ld y1, ld x2, ld y2) : a(x1, y1), b(x2, y2), v(b - a) {}
  Line shift(ld d) {
    Pt n = v.unit().perp() * d;
    return Line(a + n, b + n);
  }
  bool parallel(Line s) {
    return eq(v.cross(s.v), 0);
  }
  bool incident(Pt p) {
    return eq(v.cross(p - a), 0);
  }
  Pt projection(Pt p) {
    return a + v * proj(p - a, v);
  }
  Pt reflection(Pt p) {
    return a * 2 - p + v * 2 * proj(p - a, v);
  }
};

Line l({0,0},{4,2});
Pt p{1,3};
Pt q = l.projection(p);
Pt r = l.reflection(p);
