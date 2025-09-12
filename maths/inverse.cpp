//Inverso modular inv(a,m) vía Euclides extendido recursivo (sin requerir m primo). Requiere gcd(a,m)=1.
lli inv(lli a, lli m) {
  a %= m;
  assert(a);
  return a == 1 ? 1 : m - 1LL * inv(m, a) * m / a;
}

int main(){
  ll a=3, m=11;
  cout << inv(a,m) << "\n"; // 4, porque 3*4 ≡ 1 (mod 11)
  // Ejemplo de división modular: x / y mod m == x * inv(y,m) mod m
  return 0;
}
