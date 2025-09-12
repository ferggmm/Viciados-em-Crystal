/*Calcula n! mod p para primo pequeño p, incluso con n enorme, usando reducción por bloques de tamaño p y el hecho de que (p−1)!≡−1(modp) (Wilson) para ajustar signos. Útil dentro de combinatoria modular cuando MOD es chico.*/
lli facMod(lli n, int p) {
  lli r = 1LL;
  for (; n > 1; n /= p) {
    r = (r * ((n / p) % 2 ? p - 1 : 1)) % p;
    fore (i, 2, n % p + 1)
      r = r * i % p;
  }
  return r % p;
}

long long facMod(long long n, int p); // pega tu función arriba
int main(){
  cout << facMod(1000000000000LL, 101) << "\n";
  return 0;
}
