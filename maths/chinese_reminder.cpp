/*Compone dos congruencias x≡a.f(mod a.s) y x≡b.f(mod b.s).
Devuelve (r, lcm) con 0≤r<lcm, o (−1,−1)si no hay solución.*/
pair<lli, lli> crt(pair<lli, lli> a, pair<lli, lli> b) {
  if (a.s < b.s)
    swap(a, b);
  auto p = euclid(a.s, b.s);
  lli g = a.s * p.f + b.s * p.s, l = a.s / g * b.s;
  if ((b.f - a.f) % g != 0)
    return {-1, -1}; // no solution
  p.f = a.f + (b.f - a.f) % b.s * p.f % b.s / g * a.s;
  return {p.f + (p.f < 0) * l, l};
}
// x ≡ 2 (mod 6), x ≡ 3 (mod 9)  → no solución (incompatibles)
auto r = crt({2,6},{3,9}); // {-1,-1}
// x ≡ 2 (mod 6), x ≡ 5 (mod 9)  → solución módulo lcm(6,9)=18
auto s = crt({2,6},{5,9}); // {r,18}, con r en [0,17]