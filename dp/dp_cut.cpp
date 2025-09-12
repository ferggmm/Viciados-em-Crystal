const ll MAXN = 5E2+16, INF = ll(1E18)+16;
ll dp[MAXN][MAXN];      
bool vis[MAXN][MAXN];    
ll f_dp (ll i, ll j) {
    if (i == j) return 0; // Caso base: si es cuadrado, no se necesita cortar
    if (vis[i][j]) return dp[i][j]; 
    vis[i][j] = true;
    ll &ans = dp[i][j]; /
    ans = INF;         
    // Intentamos cortar verticalmente el rectángulo
    for (ll k = 0; 2*k <= i; k++) {
        // Cortamos en dos subrectángulos: k × j y (i-k) × j
        ans = min(ans, f_dp(k, j) + f_dp(i-k, j) + 1);
    }
    // Intentamos cortar horizontalmente el rectángulo
    for (ll k = 0; 2*k <= j; k++) {
        // Cortamos en dos subrectángulos: i × k y i × (j-k)
        ans = min(ans, f_dp(i, k) + f_dp(i, j-k) + 1);
    }
    return ans;
}
int main () {
    ll n, m;
    cin >> n >> m;       
    cout << f_dp(n, m) << '\n';
    return 0;
}
