/*Devuelve la cantidad de formas en que se puede sumar
usando las monedas coins[0...n-1] para obtener la suma "suma"*/
int contarRecursivo(vector<int>& monedas, int n, int suma,
                    vector<vector<int>> &memo) {
    if (suma == 0) return 1;
    if (suma < 0 || n == 0) return 0;
    // Si ya se calculó el subproblema, devolverlo directamente
    if (memo[n - 1][suma] != -1) return memo[n - 1][suma];
    // Contar es la suma de soluciones:
    // (i) incluyendo monedas[n-1]
    // (ii) excluyendo monedas[n-1]
    return memo[n - 1][suma] =
        contarRecursivo(monedas, n, suma - monedas[n - 1], memo) +
        contarRecursivo(monedas, n - 1, suma, memo);
}
int contarFormas(vector<int> &monedas, int suma) {
    vector<vector<int>> memo(monedas.size(), vector<int>(suma + 1, -1));
    return contarRecursivo(monedas, monedas.size(), suma, memo);
}
int main() {
    vector<int> monedas = {1, 2, 3};
    int suma = 5;
    cout << contarFormas(monedas, suma);
    return 0;
}
