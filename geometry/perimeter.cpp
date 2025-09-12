/*Calcula el perímetro de un polígono (suma de longitudes de aristas).
Problemas de “cercas”, métricas geométricas (comparar área vs perímetro).
Complejidad: O(n) tiempo, O(1) memoria.*/
ld perimeter(const vector<Pt>& pts) {
  ld sum = 0;
  fore (i, 0, sz(pts))
    sum += (pts[(i + 1) % sz(pts)] - pts[i]).length();
  return sum;
}

cout << perimeter(poly) << "\n";
