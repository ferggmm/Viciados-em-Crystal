vector<int> primos;
void criba(int n){
    vector<bool> c(n + 1, true);
    c[0] = c[1] = false;
    for(int i = 2; (i * i) <= n; i++){
        if(c[i]){
            for(int j = (i * i); j <= n; j += i){
                c[j] = false;
            }
        }
    }
    for(int i = 0; i < n; i++){
        if(c[i]){
            primos.push_back(i);
        }
    }
}
