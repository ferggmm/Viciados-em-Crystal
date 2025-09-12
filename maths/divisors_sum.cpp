vector<long long> numdivisores(int n){
    vector<long long> criba(n + 1, 0LL);
    criba[0] = 0;
    for(int i = 1; i <= n; i++){
        for(int j = i; j <= n; j += i){
            criba[j] += i;
        }
    }
    return criba;
}
