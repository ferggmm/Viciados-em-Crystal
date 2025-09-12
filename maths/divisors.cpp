vector<long long> encontrar_divisores(long long n) {
    vector<long long> divisores; // Vector para almacenar los divisores de n
    for (long long i = 1; i * i <= n; ++i) { // Recorremos hasta la raíz cuadrada de n
        if (n % i == 0) { // Si i divide a n
            divisores.push_back(i); // Agregamos el divisor i

            if (n / i != i) { // Si el cociente no es igual a i (para evitar repetir si es cuadrado perfecto)
                divisores.push_back(n / i); // Agregamos el otro divisor correspondiente
            }
        }
    }
    return divisores; // Retornamos el vector con todos los divisores
}
