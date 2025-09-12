/*Ángulo entre dos vectores (en radianes) usando acos con clamp para estabilidad numérica.*/
ld angleBetween(Pt a, Pt b) {
  ld x = a.dot(b) / a.length() / b.length();
  return acosl(max(-1.0, min(1.0, x)));
}

Pt u{1,0}, v{0,1};
cout << angleBetween(u,v) << "\n";     // ~ PI/2
