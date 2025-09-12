/*Aplica la transformada inversa cuando dp[mask] guarda acumulados sobre supermáscaras (mask ⊆ x). Recupera los valores originales (f) a partir de las sumas “hacia arriba”. Es clave para deshacer una SOS de supermáscaras (incluso para conteos de superset-frecuency, OR-convolution, etc.).
Complejidad: O(N·2^N) tiempo, O(2^N) memoria.
dp[mask] = Sum of all dp[x] such that 'mask' is a submask of 'x'*/
fore (i, 0, N)
  for (int mask = (1 << N) - 1; mask >= 0; mask--)
    if (mask >> i & 1)
      dp[mask ^ (1 << i)] += dp[mask];

int main() {
    int N = 2;                           // máscaras 0..3
    // Supón g[mask] = sum_{mask ⊆ x} f[x]
    // Tomemos f: f[00]=1, f[01]=2, f[10]=3, f[11]=4
    vector<long long> g = {1+2+3+4, 2+4, 3+4, 4}; // {10,6,7,4}
    // Inversa SOS (supermáscaras) para recuperar f:
    for (int i = 0; i < N; ++i)
    for (int mask = (1<<N)-1; mask >= 0; --mask)
        if (mask & (1<<i))
            g[mask ^ (1<<i)] -= g[mask];   // nota: resta para invertir
    // g ahora es f original: {1,2,3,4}
    cout << g[0] << " " << g[1] << " " << g[2] << " " << g[3] << "\n";
    return 0;
}
