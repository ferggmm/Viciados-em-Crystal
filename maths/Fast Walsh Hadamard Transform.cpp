/*Fast Walsh Hadamard Transform
 FWHT para convoluciones rápidas en dominios XOR/OR/AND (Walsh-Hadamard). Sirve para hacer convoluciones de subsets en O(nlog⁡n) sobre vectores de tamaño potencia de 2.
 Complejidad: O(nlog⁡n). Memoria O(n).template <char op, bool inv = false, class T>*/
vector<T> FWHT(vector<T> f) {
  int n = f.size();
  for (int k = 0; (n - 1) >> k; k++)
    for (int i = 0; i < n; i++)
      if (i >> k & 1) {
        int j = i ^ (1 << k);
        if (op == '^')
          f[j] += f[i], f[i] = f[j] - 2 * f[i];
        if (op == '|')
          f[i] += (inv ? -1 : 1) * f[j];
        if (op == '&')
          f[j] += (inv ? -1 : 1) * f[i];
      }
  if (op == '^' && inv)
    for (auto& i : f) i /= n;
  return f;
}
// Pega arriba FWHT. Convolución XOR: H = F ⊕ G
int main(){
  vector<double> F = {1,2,3,4}, G = {5,6,7,8};
  auto A = FWHT<'^', false>(F);
  auto B = FWHT<'^', false>(G);
  for (int i=0;i<(int)A.size();++i) A[i] *= B[i];
  auto H = FWHT<'^', true>(A);
  for (auto x: H) cout << (long long)llround(x) << " ";
  cout << "\n";
  return 0;
}
