/*Encuentra una raíz primitiva módulo primo p, es decir, un generador del grupo multiplicativo (\mathbb{Z}/p\mathbb{Z})^\*`. Útil para **NTT** o problemas de potencia/discretos. **Complejidad:** Aproximadamente \(O(\sqrt{p}) en el peor caso del bucle anidado.*/
int primitive(int p) {
  auto fpow = [&](lli x, int n) {
    lli r = 1;
    for (; n > 0; n >>= 1) {
      if (n & 1)
        r = r * x % p;
      x = x * x % p;
    }
    return r;
  };

  for (int g = 2; g < p; g++) {
    bool can = true;
    for (int i = 2; i * i < p; i++)
      if ((p - 1) % i == 0) {
        if (fpow(g, i) == 1)
          can = false;
        if (fpow(g, (p - 1) / i) == 1)
          can = false;
      }
    if (can)
      return g;
  }
  return -1;
}
int primitive(int p);
int main(){
  int p = 998244353;
  cout << primitive(p) << "\n"; // típicamente 3
  return 0;
}
