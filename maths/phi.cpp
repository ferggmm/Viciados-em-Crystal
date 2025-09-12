/*Euler φ(n) por factorización ingenua (divisores hasta n\sqrt{n}n​). Útil para un solo n o pocos n.
Complejidad:  O(sqrt{n}) tiempo; memoria O(1).*/
lli phi(lli n) {
  if (n == 1)
    return 0;
  lli r = n;
  for (lli i = 2; i * i <= n; i++)
    if (n % i == 0) {
      while (n % i == 0) n /= i;
      r -= r / i;
    }
  if (n > 1)
    r -= r / n;
  return r;
}

int main(){
  cout << phi(36) << "\n"; // 12
  cout << phi(97) << "\n"; // 96 (primo)
  return 0;
}
