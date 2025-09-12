/*Devuelve la distancia mínima de un punto al borde del círculo (cero si está dentro). Útil para “clearance”, penalizaciones o chequear colisiones.
/*Distancia del punto p al borde del círculo c (>=0) */
ld distance(Pt p, Cir c) {
  return max(0.L, (p - c).length() - c.r);
}

Pt p{1,2}; Cir C({0,0}, 2);
cout << distance(p, C) << "\n";
