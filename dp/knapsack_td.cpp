// Devuelve el valor máximo que se puede colocar en una mochila de capacidad C
int mochilaRec(int C, vector<int> &valor, vector<int> &peso, int n,
                                        vector<vector<int>> &memo) {
    // Caso base
    if (n == 0 || C == 0)
        return 0;
    if (memo[n][C] != -1)
        return memo[n][C];
    int tomar = 0;
    // Tomar el objeto n-ésimo si no excede la capacidad de la mochila
    if (peso[n - 1] <= C)
        tomar = valor[n - 1] + mochilaRec(C - peso[n - 1], valor, peso, n - 1, memo);
    // No tomar el objeto n-ésimo
    int noTomar = mochilaRec(C, valor, peso, n - 1, memo);
    return memo[n][C] = max(tomar, noTomar);
}
int mochila(int C, vector<int> &valor, vector<int> &peso) {
    int n = valor.size();
    vector<vector<int>> memo(n + 1, vector<int>(C + 1, -1));
    return mochilaRec(C, valor, peso, n, memo);
}
int main() {
    vector<int> valor = {1, 2, 3};
    vector<int> peso = {4, 5, 1};
    int C = 4;
    cout << mochila(C, valor, peso) << endl;
    return 0;
}
