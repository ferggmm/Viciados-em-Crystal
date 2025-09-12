/*Devuelve la cantidad de caminos unicos con bloqueos:*/
int uw(int n, int m, vector<pair<int,int>>& bombas){
    vector<vector<int>> dp(n, vector<int>(m, 0));
    dp[0][0] = 1;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            if(find(bombas.begin(), bombas.end(), make_pair(i,j)) != bombas.end()){
                dp[i][j] = 0;
                continue;
            }
            if(i - 1 >= 0) dp[i][j] += dp[i - 1][j];
            if(j - 1 >= 0) dp[i][j] += dp[i][j - 1];
        }
    }
    return dp[n - 1][m - 1];
}

int main() {
    int n, m, q, x, y;
    cin >> n >> m >> q;
    vector<pair<int,int>> bombas(q);
    for(int i = 0; i < q; i++){
        cin >> bombas[i].first >> bombas[i].second;
    }
    cout << uw(n, m, bombas) << endl;
    return 0;
}
