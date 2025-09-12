/*Calcula el área de un polígono con la fórmula de Shoelace (determinante).
Problemas directos de “área de figura”, validar orientación de vértices (área positiva = CCW, negativa = CW), comparaciones geométricas.
Complejidad: O(n) tiempo, O(1) memoria.*/
ld area(const vector<Pt>& pts) {
  ld sum = 0;
  fore (i, 0, sz(pts))
    sum += pts[i].cross(pts[(i + 1) % sz(pts)]);
  return abs(sum) / 2;
}

cout << area(poly) << "\n";