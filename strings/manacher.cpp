/*Manacher Algorithm (O(n))
Dado un string s, encuentra para cada posicion el radio maximo de palindromos
centrados ahi. 
- pal[0][i]: radio de palindromos pares centrados entre s[i-1] y s[i]
- pal[1][i]: radio de palindromos impares centrados en s[i]*/

template<class T>
vector<vector<int>> manacher(const T& s) {
    int n = (int)s.size();
    vector<vector<int>> pal(2, vector<int>(n, 0));

    for(int k = 0; k < 2; k++) {
        int l = 0, r = 0;
        for(int i = 0; i < n; i++) {
            int t = r - i + !k;
            if(i < r)
                pal[k][i] = min(t, pal[k][l + t]);
            int p = i - pal[k][i], q = i + pal[k][i] - !k;
            while(p >= 1 && q + 1 < n && s[p - 1] == s[q + 1]) {
                pal[k][i]++;
                p--;
                q++;
            }
            if(q > r) {
                l = p;
                r = q;
            }
        }
    }
    return pal;
}
