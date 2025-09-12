/*Multiplicación modular segura por suma y duplicado (evita overflow de ll cuando mod es grande). Útil en Miller–Rabin, Pollard Rho, etc.
Complejidad: O(log y) tiempo, O(1) memoria.*/
lli mul(lli x, lli y, lli mod) {
  lli r = 0LL;
  for (x %= mod; y > 0; y >>= 1) {
    if (y & 1)
      r = (r + x) % mod;
    x = (x + x) % mod;
  }
  return r;
}
int main() {
  ll a = (1LL<<62), b = (1LL<<62), mod = (ll)1e18+7;
  cout << mul(a,b,mod) << "\n";
  return 0;
}
