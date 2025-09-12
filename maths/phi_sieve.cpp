//Criba de Euler/Fermat φ(n) para todos los n < N y marcado de primalidad en un bitset. Devuelve phi[i] = φ(i) para cada i.
bitset<N> isPrime;
int phi[N];

void phiSieve() {
  isPrime.set();
  iota(phi, phi + N, 0);
  fore (i, 2, N)
    if (isPrime[i])
      for (int j = i; j < N; j += i) {
        isPrime[j] = (i == j);
        phi[j] = phi[j] / i * (i - 1);
      }
}

const int N = 1000005;
int main() {
  phiSieve();
  cout << phi[10] << "\n";            // φ(10)=4
  cout << (isPrime[97] ? "prime" : "not prime") << "\n";
  return 0;
}
