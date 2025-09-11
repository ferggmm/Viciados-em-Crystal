/*Kadane (O(n)) — Máxima suma de subarreglo contiguo.
Funciona incluso si todos los números son negativos.*/
long long kadane_sum(const vector<long long>& a) {
    long long best = LLONG_MIN, cur = 0;
    for(auto x : a) {
        cur = max(x, cur + x);
        best = max(best, cur);
    }
    return best;
}
