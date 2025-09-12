/*Interpolación Lagrange genérica: permite evaluar en kkk con puntos arbitrarios x[i] y valores y[i]. Útil cuando los nodos no son consecutivos ni uniformes.
Complejidad: O(n^2) por evaluación (tal cual el comentario). Memoria O(n).*/
template <class T>
T Lagrange(vector<T>& x, vector<T>& y, lli k) { // O(sz(x) ^ 2)
  T ans = 0;
  fore (i, 0, sz(x)) {
    T num = 1, den = 1;
    fore (j, 0, sz(x)) {
      if (j == i)
        continue;
      num *= (T(k) - x[j]);
      den *= (x[i] - x[j]);
    }
    ans += y[i] * num / den;
  }
  return ans;
}
int main(){
  vector<long double> X = {0,2,5}, Y = {1,4,10}; // f(0)=1,f(2)=4,f(5)=10
  cout << fixed << setprecision(6) << Lagrange(X,Y,(ll)3) << "\n";
  return 0;
}
