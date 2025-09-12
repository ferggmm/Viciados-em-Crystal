/*Calcula el área de intersección entre un círculo y un polígono (puede incluir cortes por arcos y segmentos).
 Complejidad: O(n) tiempo, O(n) memoria.*/
ld commonArea(Cir c, const vector<Pt>& poly) {
  ld sum = 0;
  fore (i, 0, sz(poly))
    sum += commonArea(c, poly[i], poly[(i + 1) % sz(poly)]);
  return abs(sum);
}

Cir C({0,0}, 3);
vector<Pt> poly = {{-2,-2},{2,-2},{2,2},{-2,2}};
cout << commonArea(C, poly) << "\n";