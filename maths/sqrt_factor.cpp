/*Factoriza un n (grande) por trial division con una lista de primes ya construida (típicamente hasta n\sqrtn​).*/
map<int, int> factorize(lli n) {
  map<int, int> cnt;
  for (int p : primes) {
    if (p > n)
      break;
    while (n % p == 0) {
      cnt[p]++;
      n /= p;
    }
  }
  if (n > 1)
    cnt[n]++;
  return cnt;
}
// primes debe estar llena (criba previa)
auto mp = factorize(1'000'000'007LL - 1); // ejemplo
