/*Proyección escalar proj(a,b) de un vector a sobre b (se usa en Line::projection/reflection).*/

ld proj(Pt a, Pt b) {
  return a.dot(b) / b.length();
}

Pt a{1,3}, b{4,2};
ld t = proj(a, b);      // componente de a en la dirección de b, en unidades de |b|
