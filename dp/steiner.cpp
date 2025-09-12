/*DP sobre subconjuntos para resolver el Steiner Tree problem: conectar 
nodos especiales en un grafo con costo mínimo.
Complejidad: O(n·2^k + n²·2^k), donde k = número de nodos especiales.
Statement breve:
Dado un grafo con n nodos y un conjunto de k nodos especiales, encuentra el costo 
mínimo para conectarlos (permitiendo usar nodos extra).
Connect special nodes by a minimum spanning tree
special nodes [0, k)*/
fore (u, k, n)
  fore (a, 0, k)
    umin(dp[u][1 << a], dist[u][a]);
fore (A, 0, (1 << k))
  fore (u, k, n) {
    for (int B = A; B > 0; B = (B - 1) & A)
      umin(dp[u][A], dp[u][B] + dp[u][A ^ B]);
    fore (v, k, n)
      umin(dp[v][A], dp[u][A] + dist[u][v]);
  }
// dp[u][mask] = costo de conectar subconjunto mask terminando en u
cout << dp[any][(1<<k)-1] << "\n";  // costo mínimo conectando todos los especiales
