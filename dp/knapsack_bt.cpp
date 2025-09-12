// Devuelve el valor máximo que se puede colocar en una mochila de capacidad C
int mochila(int C, vector<int> &valor, vector<int> &peso) {
    int n = peso.size();
    vector<vector<int>> dp(n + 1, vector<int>(C + 1));
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= C; j++) {
            if (i == 0 || j == 0)
                dp[i][j] = 0;
            else {
                int tomar = 0;
                if(peso[i - 1] <= j)
                    tomar = valor[i - 1] + dp[i - 1][j - peso[i - 1]];
                // No tomar el objeto i-ésimo
                int noTomar = dp[i - 1][j];
                dp[i][j] = max(tomar, noTomar);
            }
        }
    }
    return dp[n][C];
}
int main() {
    vector<int> valor = {1, 2, 3};
    vector<int> peso = {4, 5, 1};
    int C = 4;

    cout << mochila(C, valor, peso) << endl;
    return 0;
}