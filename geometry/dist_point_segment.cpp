/*Distancia mínima de un punto p a un segmento s. Considera si el más cercano es un extremo o el pie interior.
Complejidad: Tiempo O(1), Memoria O(1)*/
ld distance(Pt p, Seg s) {
if (le((p - s.a).dot(s.b - s.a), 0)) return (p - s.a).length();
  if (le((p - s.b).dot(s.a - s.b), 0)) return (p - s.b).length();
  return abs((s.a - p).cross(s.b - p) / (s.b - s.a).length());
}

Pt p{2,3};
Seg s({0,0},{4,2});
ld d = distance(p, s);