/*Precomputar la tabla de binomiales i/j(triángulo de Pascal) hasta N. Sirve para combinatoria masiva en O(1) por query después del precompute (conteos, stars & bars, DP combinatoria, etc.).
Complejidad: tiempo y memoria O(N²).*/
fore (i, 0, N) {
  choose[i][0] = choose[i][i] = 1;
  for (int j = 1; j <= i; j++)
    choose[i][j] = choose[i - 1][j - 1] + choose[i - 1][j];
}

const int N = 10;
long long choose[N+1][N+1];

int main() {
  for (int i = 0; i <= N; ++i) {
    choose[i][0] = choose[i][i] = 1;
    for (int j = 1; j < i; ++j)
      choose[i][j] = choose[i-1][j-1] + choose[i-1][j];
  }
  cout << choose[5][2] << "\n"; // 10
  return 0;
}
