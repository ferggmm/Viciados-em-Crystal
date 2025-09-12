int factoriza(int n) {
    map<int, int> factores; 
    for (auto p : primes) {
        while ((n % p) == 0) { 
            n /= p;           
            factores[p]++; 
        }
    }
    if (n > 1) factores[n]++;
    int cnt(1); 
    for (auto e : factores) {
        cnt *= (e.second + 1); //Fórmula para contar divisores: multiplicar (exponente+1) para cada factor
    }
    return cnt; 
}
