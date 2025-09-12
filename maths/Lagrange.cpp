 /*Interpolación Lagrange en puntos consecutivos x=0,1,…,: dado el vector y[i] = f(i), permite evaluar f(k) para entero (o tipo escalar) k en O(n). Útil para extender secuencias/polinomios a índices grandes sin reconstruir el polinomio.*/
template <class T>
struct Lagrange {
  int n;
  vector<T> y, suf, fac;

  Lagrange(vector<T>& y) : n(sz(y)), y(y), suf(n + 1, 1), fac(n, 1) {
    fore (i, 1, n)
      fac[i] = fac[i - 1] * i;
  }

  T operator[](lli k) {
    for (int i = n - 1; i >= 0; i--) suf[i] = suf[i + 1] * (k - i);

    T pref = 1, val = 0;
    fore (i, 0, n) {
      T num = pref * suf[i + 1];
      T den = fac[i] * fac[n - 1 - i];
      if ((n - 1 - i) % 2)
        den *= -1;
      val += y[i] * num / den;
      pref *= (k - i);
    }
    return val;
  }
};

int main() {
  // f(x) = x^2  en x=0..4  → y = {0,1,4,9,16}
  vector<long double> y = {0,1,4,9,16};
  Lagrange<long double> L(y);
  cout << fixed << setprecision(6) << L[(long long)10] << "\n"; // ~100
  return 0;
}
