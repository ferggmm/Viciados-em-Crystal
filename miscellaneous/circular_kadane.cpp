/*Kadane circular: máximo sum en arreglo tratado como circular.
Caso borde: si todas son negativas, devuelve el máximo (no vacío).*/
long long kadane_circular(const vector<long long>& a) {
    long long best_lin = kadane_sum(a);            // normal
    long long total = 0;
    vector<long long> inv(a.size());
    for(int i = 0; i < (int)a.size(); ++i) total += a[i], inv[i] = -a[i];
    long long min_sub = -kadane_sum(inv);          // mínimo subarreglo
    if(min_sub == total) return best_lin;         // todos negativos -> no usar circular
    return max(best_lin, total - min_sub);
}

vector<long long> b = {5, -2, 3, 4};
cout << kadane_circular(b) << "\n"; // 12 (3+4+5)
