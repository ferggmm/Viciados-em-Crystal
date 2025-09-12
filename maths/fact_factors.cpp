//Devuelve los exponentes de cada primo en la descomposición de n!
vector<ii> factorialFactors(lli n) {
  vector<ii> fac;
  for (auto p : primes) {
    if (n < p)
      break;
    lli mul = 1LL, k = 0;
    while (mul <= n / p) {
      mul *= p;
      k += n / mul;
    }
    fac.emplace_back(p, k);
  }
  return fac;
}
// ej: 10! = 2^8 * 3^4 * 5^2 * 7^1
for (auto [p,e] : factorialFactors(10)) cout<<p<<":"<<e<<" ";
