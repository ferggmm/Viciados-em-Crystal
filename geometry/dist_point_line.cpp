/*Distancia mínima de un punto p a una línea infinita l (longitud entre p y su proyección).
Complejidad: Tiempo O(1), Memoria O(1)*/
ld distance(Pt p, Line l) {
  Pt q = l.projection(p);
  return (p - q).length();
}

Pt p{1,3};
Line l({0,0},{4,2});
ld d = distance(p, l);  // o distance_point_line(p,l) si lo renombras al incluir