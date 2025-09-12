/*Fpow Exponenciación rápida xnx^nxn por binario para cualquier tipo T con * y constructor T(1). Útil para potencias grandes (matrices, números modulares, etc.).
 Complejidad: O(log n) tiempo, O(1) memoria.*/
template <class T>
T fpow(T x, lli n) {
  T r(1);
  for (; n > 0; n >>= 1) {
    if (n & 1)
      r = r * x;
    x = x * x;
  }
  return r;
}

template<class T> T fpow(T x, long long n); // declara si no vas a incluir
int main() {
  long long x = 3, n = 13;
  cout << fpow(x, n) << "\n"; // 3^13
  return 0;
}
