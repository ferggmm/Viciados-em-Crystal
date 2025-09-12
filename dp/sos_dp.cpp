/*Aplica la Transformada SOS (“sum over subsets/supersets”) para acumular, en dp[mask], la suma de valores sobre todos los submáscaras de mask (o, en la variante, sobre todos los supermáscaras que contienen a mask). Útil en DP sobre bits para combinatoria de subconjuntos, conteos de frecuencias por máscara, convoluciones OR/AND rápidas, etc.
Complejidad: O(N·2^N) tiempo, O(2^N) memoria, donde N es #bits.
dp[mask] = Sum of all dp[x] where x is a submask of mask */
fore (i, 0, N) // N = amount of bits
  fore (mask, 0, 1 << N)
    if (mask >> i & 1)
      dp[mask] += dp[mask ^ (1 << i)];

/* dp[mask] = Sum of all dp[x] where mask is a submask of x */
fore (i, 0, N)
  for (int mask = (1 << N) - 1; mask >= 0; mask--)
    if (mask >> i & 1)
      dp[mask ^ (1 << i)] += dp[mask];

int main() {
  int N = 3;                 // 3 bits -> 0..7
  vector<long long> dp(1<<N, 0);
  // Ejemplo: frecuencia por máscara f[mask]
  dp[0b000] = 1;
  dp[0b001] = 2;
  dp[0b010] = 3;
  dp[0b100] = 4;             // el resto 0
  // Queremos g[mask] = sum_{sub ⊆ mask} f[sub]
  for (int i = 0; i < N; ++i)
    for (int mask = 0; mask < (1<<N); ++mask)
      if (mask & (1<<i))
        dp[mask] += dp[mask ^ (1<<i)];
  // g[111] = 1+2+3+4 = 10
  cout << dp[0b111] << "\n"; // 10
  return 0;
}
