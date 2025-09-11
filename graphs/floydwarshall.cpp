const int N = 105;
const int INF = 1e9;

int g[N][N], dist[N][N];
int n;

void floydWarshall() {
  fore(u, 1, n + 1)
    fore(v, 1, n + 1)
      dist[u][v] = (u == v ? 0 : g[u][v]);
  fore(k, 1, n + 1)
    fore(u, 1, n + 1)
      fore(v, 1, n + 1)
        dist[u][v] = min(dist[u][v], dist[u][k] + dist[k][v]);
}

int main() {
  n = 4; // Inicializar g con INF
  fore(i, 1, n + 1) fore(j, 1, n + 1) g[i][j] = INF; // Agregar aristas
  g[1][2] = 5;
  g[2][3] = 2;
  g[3][4] = 1;
  g[1][4] = 10;
  floydWarshall(); // Imprimir distancias mínimas entre todos los pares
  fore(i, 1, n + 1) {
    fore(j, 1, n + 1) {
      if(dist[i][j] >= INF) cout << "INF ";
      else cout << dist[i][j] << ' ';
    }
    cout << '\n';
  }
  return 0;

}
