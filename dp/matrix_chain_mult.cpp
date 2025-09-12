/*DP clásico de multiplicación de matrices. Encuentra el orden óptimo de multiplicación.
Complejidad: O(n³) tiempo, O(n²) memoria.
Statement breve:
Dadas n matrices con dimensiones compatibles, determina el orden de multiplicación que minimiza el número total de operaciones escalares.*/
int dp(int l, int r) {
  if (l > r) return 0;
  int& ans = mem[l][r];
  if (!done[l][r]) {
    done[l][r] = true, ans = inf;
    fore (k, l, r + 1) // split in [l, k] [k + 1, r]
      ans = min(ans, dp(l, k) + dp(k + 1, r) + add);
  }
  return ans;
}
cout << dp(1,n) << "\n";   // costo mínimo para multiplicar n matrices
