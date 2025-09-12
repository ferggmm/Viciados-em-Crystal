/*Optimización de Knuth para DP de intervalos. Reduce de O(n³) a O(n²).
Complejidad: O(n²) tiempo, O(n²) memoria.
Statement breve:
Dado un arreglo de n elementos, únelos secuencialmente en cualquier orden.
El costo de unir un segmento [l, r] es cost(l,r). Encuentra el costo mínimo para unir todo el arreglo.*/
lli dp[N][N];
int opt[N][N];
fore (len, 1, n + 1)
  fore (l, 0, n) {
    int r = l + len - 1;
    if (r > n - 1)
      break;
    if (len <= 2) {
      dp[l][r] = 0;
      opt[l][r] = l;
      continue;
    }
    dp[l][r] = INF;
    fore (k, opt[l][r - 1], opt[l + 1][r] + 1) {
      lli cur = dp[l][k] + dp[k][r] + cost(l, r);
      if (cur < dp[l][r]) {
        dp[l][r] = cur;
        opt[l][r] = k;
      }
    }
  }

cout << dp[0][n-1] << "\n";  // costo mínimo de unir [0,n-1]
