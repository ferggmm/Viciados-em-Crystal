/*Implementa el clásico 0/1 Knapsack con DP de una dimensión: máximo valor alcanzable con límite de peso MaxW. Recorre x decreciente para evitar reusar el mismo ítem 2+ veces.
Complejidad: O(n·MaxW) tiempo, O(MaxW) memoria.*/
fore (i, 0, n)
  for (int x = MaxW; x >= w[i]; x--)
    umax(dp[x], dp[x - w[i]] + cost[i]);

int main() {
  int n = 4, MaxW = 7;
  vector<int> w = {6, 4, 3, 2};        // pesos
  vector<int> val = {30, 20, 14, 16};  // valores
  vector<int> dp(MaxW+1, 0);
  for (int i = 0; i < n; ++i)
    for (int x = MaxW; x >= w[i]; --x)
      dp[x] = max(dp[x], dp[x - w[i]] + val[i]);
  cout << dp[MaxW] << "\n";// 30 (2+4+? -> óptimo 4+3=7 -> 20+14=34) => 34
  return 0;
}
