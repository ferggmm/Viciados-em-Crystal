/*Devuelve el total de formas distintas de obtener la suma usando n monedas
de diferentes denominaciones*/
int contarFormas(vector<int>& monedas, int suma) {
    int n = monedas.size();
    // Arreglo 2D donde n es el número de denominaciones de monedas
    // y suma es la suma objetivo
    vector<vector<int>> dp(n + 1, vector<int>(suma + 1, 0));
    dp[0][0] = 1;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= suma; j++) {
            // Agregar las formas sin usar la moneda actual
            dp[i][j] += dp[i - 1][j];
            if ((j - monedas[i - 1]) >= 0) {
                // Agregar las formas usando la moneda actual
                dp[i][j] += dp[i][j - monedas[i - 1]];
            }
        }
    }
    return dp[n][suma];
}
int main() {
    vector<int> monedas = {1, 2, 3};
    int suma = 5;
    cout << contarFormas(monedas, suma);
    return 0;
}
