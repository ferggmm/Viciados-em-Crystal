/*Calcula el área de intersección entre dos círculos (0, tangentes, contenidos, intersectan). Usa casos borde y fórmulas con acos.
/*Área de intersección de dos círculos (ld = long double) */
ld commonArea(Cir a, Cir b) {
  if (le(a.r, b.r)) swap(a, b);
  ld d = (a - b).length();
  if (leq(d + b.r, a.r)) return b.r * b.r * PI;   // b dentro de a
  if (geq(d, a.r + b.r)) return 0.0L;             // disjuntos
  auto angle = [&](ld x, ld y, ld z) {
    return acos((x*x + y*y - z*z) / (2*x*y));
  };
  auto cut = [&](ld ang, ld r) { return (ang - sin(ang)) * r * r / 2; };
  ld a1 = angle(d, a.r, b.r), a2 = angle(d, b.r, a.r);
  return cut(2*a1, a.r) + cut(2*a2, b.r);
}

Cir A({0,0}, 3), B({2,0}, 2);
cout << fixed << setprecision(12) << commonArea(A,B) << "\n";