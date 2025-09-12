const ll MAXN = 16, MASK = 1<<MAXN, INF = ll(1E18)+16;
ll dp[MASK];        // dp[mask] = máxima ganancia al dividir el subconjunto 'mask'
bool vis[MASK];     // vis[mask] = ya fue calculado el dp[mask]
ll prec[MASK];      // prec[mask] = ganancia de tomar todo el grupo representado por 'mask' junto
ll mat[MAXN][MAXN]; // matriz de entrada (ganancia entre pares de nodos)
ll f_dp (ll mask) {
    // Caso base: si hay 0 o 1 elementos en el grupo, ganancia = prec[mask]
    if (__builtin_popcountll(mask) <= 1) return prec[mask];
    if (vis[mask]) return dp[mask]; // Memoización
    vis[mask] = true;
    ll &ans = dp[mask];
    ans = -INF;
    // Opción 1: tomar el grupo entero como está
    ans = max(ans, prec[mask]);
    // Opción 2: particionar el grupo en dos subconjuntos disjuntos no vacíos
    for (ll imask = (mask-1)&mask; imask > 0; imask--, imask &= mask) {
        // f_dp(imask) + f_dp(mask^imask): dividir mask en imask y lo que queda
        ans = max(ans, f_dp(imask) + f_dp(mask^imask));
    }
    return ans;
}
int main () {
    ll n; cin >> n;
    for (ll i = 0; i < n; i++) {
        for (ll j = 0; j < n; j++) {
            cin >> mat[i][j];
        }
    }
    // prec[mask] = suma de mat[i][j] para todos los pares i < j en el subconjunto 'mask'
    for (ll imask = 0; imask < (1<<n); imask++) {
        for (ll i = 0; i < n; i++) {
            if (!(imask>>i&1)) continue; // si i no está en imask, lo ignoramos
            for (ll j = i+1; j < n; j++) {
                if (!(imask>>j&1)) continue;
                prec[imask] += mat[i][j]; // sumamos contribución del par (i, j)
            }
        }
    }
    cout << f_dp((1<<n)-1) << '\n';
    return 0;
}
