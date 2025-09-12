/*Fraction Racional exacto con reducción por gcd, signo normalizado y operadores aritméticos/comparación/print. Ideal para evitar errores de punto flotante en geometría/DP.
 Complejidad: cada operación O(log max|a,b|) por gcd. Memoria O(1) por obj.
*/
 struct Frac {
  lli num, den;
  Frac(lli a = 0, lli b = 1) {
    lli g = gcd(a, b);
    num = a / g, den = b / g;
    if (den < 0)
      num *= -1, den *= -1;
  }

  bool operator<(const Frac& f) const {
    return num * f.den < f.num * den;
  }

  bool operator==(const Frac& f) const {
    return num == f.num && den == f.den;
  }

  bool operator!=(const Frac& f) const {
    return !(*this == f);
  }

  friend Frac abs(const Frac& f) {
    return Frac(abs(f.num), f.den);
  }

  friend ostream& operator<<(ostream& os, const Frac& f) {
    return os << f.num << "/" << f.den;
  }

  Frac operator-() const {
    return Frac(-num, den);
  }

  double operator()() const {
    return double(num) / double(den);
  }

  Frac operator*(const Frac& f) {
    return Frac(num * f.num, den * f.den);
  }

  Frac operator/(const Frac& f) {
    return Frac(num * f.den, den * f.num);
  }

  Frac operator+(const Frac& f) {
    lli k = lcm(den, f.den);
    return Frac(num * (k / den) + f.num * (k / f.den), k);
  }

  Frac operator-(const Frac& f) {
    lli k = lcm(den, f.den);
    return Frac(num * (k / den) - f.num * (k / f.den), k);
  }
};

int main() {
  Frac a(1,3), b(2,5);
  cout << a + b << "\n";     // 11/15
  cout << a * b << "\n";     // 2/15
  cout << (a < b) << "\n";   // 1
  return 0;
}
