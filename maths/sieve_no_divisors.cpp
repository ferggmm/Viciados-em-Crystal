vector<int> divisores(int n){
    vector<int> criba(n + 1, 2);
    criba[0] = 0;
    criba[1] = 1;
    for(int i = 2; i <= n; i++){
        for(int j = i * 2; j <= n; j += i){
            ++criba[j];
        }
    }
    return criba;
}
