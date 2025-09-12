/*Tipo Seg (segmento) con operaciones: contains(p), intersects(other), intersection(other) (cuando existe), etc.*/
 struct Seg {
  Pt a, b, v;
  Seg() {}
  Seg(Pt a, Pt b) : a(a), b(b), v(b - a) {}
  Seg(ld x1, ld y1, ld x2, ld y2) : a(x1, y1), b(x2, y2), v(b - a) {}
  bool contains(Pt p) {
    if (!eq(v.cross(p - a), 0)) return false;
    return geq((p - a).dot(p - b), 0);
  }

  bool intersects(Seg s) {
    auto ccw = [](Pt a, Pt b, Pt c) { return sgn((b - a).cross(c - a)); };
    if (ccw(a, b, s.a) * ccw(a, b, s.b) > 0) return false;
    if (ccw(s.a, s.b, a) * ccw(s.a, s.b, b) > 0) return false;
    return true;
  }

  Pt intersection(Seg s) {
    if (intersects(s)) return a + v * ((s.a - a).cross(s.v) / v.cross(s.v));
    return a + v * ((s.a - a).cross(s.v) / v.cross(s.v));
  }
};
// auto P = s1.intersection(s2); // si necesitas el punto de cruce
Seg s1({0,0},{4,2}), s2({2,0},{2,3});
bool hit = s1.intersects(s2);

