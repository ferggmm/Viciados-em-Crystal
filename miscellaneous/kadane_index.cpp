/*Devuelve {best_sum, L, R} del subarreglo máximo.
Si hay múltiples, retorna uno cualquiera.*/
tuple<long long,int,int> kadane_with_indices(const vector<long long>& a) {
    long long best = LLONG_MIN, cur = 0;
    int L = 0, R = -1, start = 0;
    for(int i = 0; i < (int)a.size(); ++i) {
        if(cur + a[i] < a[i]) { cur = a[i]; start = i; }
        else cur += a[i];
        if(cur > best) { best = cur; L = start; R = i; }
    }
    return {best, L, R};
}

auto [sum, L, R] = kadane_with_indices(a);
// sum = 6, L = 3, R = 6
