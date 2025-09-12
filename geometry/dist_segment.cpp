/*Distancia mínima entre dos segmentos a y b. Si se intersectan → 0; si no, mínimo de 4 distancias punto–segmento cruzadas.
Complejidad: Tiempo O(1), Memoria O(1)*/
ld distance(Seg a, Seg b) {
  if (a.intersects(b)) return 0;
  return min({distance(a.a, b), distance(a.b, b), distance(b.a, a), distance(b.b, a)});
}

Seg a({0,0},{4,2}), b({3,3},{5,5});
ld d = distance(a, b);