template <class T>
struct Mat : vector<vector<T>> {         // Hereda de vector de vectores
  int n, m;                              // Dimensiones de la matriz (filas, columnas)
  // Constructor: inicializa una matriz de n x m con ceros
  Mat(int n, int m) : vector<vector<T>>(n, vector<T>(m)), n(n), m(m) {}
  // Sobrecarga del operador * para multiplicar dos matrices
  Mat<T> operator*(const Mat<T>& other) {
    assert(m == other.n);               // Las dimensiones deben ser compatibles
    Mat<T> ans(n, other.m);             // Matriz resultado de tamaño n x other.m
    fore(k, 0, m)
      fore(i, 0, n)
        fore(j, 0, other.m)
          ans[i][j] += (*this)[i][k] * other[k][j]; // Producto escalar de fila y columna
    return ans;                          // Devuelve la matriz resultante
  }
  // Exponenciación rápida de matrices: eleva la matriz a la potencia k
  Mat<T> pow(lli k) {
    assert(n == m);                      // Solo se puede elevar matrices cuadradas
    Mat<T> r(n, n);                      // Matriz identidad inicial (r)
    Mat<T> x = *this;                    // Copia de la matriz original
    // Inicializa r como la matriz identidad
    fore(i, 0, n)
      r[i][i] = 1;
    // Exponenciación binaria: r = this^k
    for (; k > 0; k >>= 1) {
      if (k & 1) r = r * x;              // Si el bit está encendido, multiplicar
      x = x * x;                         // Cuadrar la matriz en cada paso
    }
    return r;
  }
};
int main() {
  lli n;
  cin >> n;                              // Leer el índice n del término Fibonacci
  if (n == 0) {                          // Caso base: F(0) = 0
    cout << 0 << '\n';
    return 0;
  }
  // Matriz base para recurrencia de Fibonacci:
  // [ F(n)   ]   = [1 1]^n-1 * [F(1)]
  // [ F(n-1) ]     [1 0]       [F(0)]
  Mat<lli> fib(2, 2);
  fib[0][0] = 1; fib[0][1] = 1;
  fib[1][0] = 1; fib[1][1] = 0;
  // Eleva la matriz a la potencia (n-1)
  Mat<lli> res = fib.pow(n - 1);
  // El término F(n) está en la posición [0][0] después de la exponenciación
  cout << res[0][0] << '\n';
}
