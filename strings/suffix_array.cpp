/*Suffix Array con LCP y RMQ (Sparse Table)
- Construye SA de s + '\0' (sentinela).
- pos[i]: rank del sufijo que empieza en i.
- lcp(i, j): LCP entre sufijos que empiezan en i y j (O(1) con RMQ).
Notas:
- T tipicamente es std::string, pero funciona con contenedores similares.*/
template<class T>
struct SuffixArray {
    int n;               // tamano de s con sentinela
    T s;                 // string con sentinela '\0'
    vector<int> sa;      // sufijo i-esimo en orden: empieza en sa[i]
    vector<int> pos;     // pos[i] = rank del sufijo que empieza en i
    vector<vector<int>> sp; // sparse table sobre LCP en orden de SA (h)

    SuffixArray(const T& x) {
        // Copiamos y agregamos sentinela '\0'
        s = x;
        s.push_back(0);
        n = (int)s.size();
        sa.resize(n);
        pos.resize(n);
        // Inicializacion por primer caracter
        for(int i = 0; i < n; ++i) {
            sa[i] = i;
            pos[i] = (int)(unsigned char)s[i]; // rank inicial por char
        }
        // Doblado (prefix doubling) con counting sort estable
        vector<int> nsa(n), npos(n);
        int K = max(260, n + 5);
        vector<int> cnt(K, 0);
        auto counting_sort_by_pos = [&](int k) {
            fill(cnt.begin(), cnt.end(), 0);
            for(int i = 0; i < n; ++i) cnt[pos[i]]++;
            partial_sum(cnt.begin(), cnt.end(), cnt.begin());

            for(int i = n - 1; i >= 0; --i) {
                int idx = (sa[i] - k + n) % n;
                nsa[--cnt[pos[idx]]] = idx;
            }
            sa = nsa;
        };
        for(int k = 0; k < n; k ? k <<= 1 : k++) {
            counting_sort_by_pos(k);
            npos[sa[0]] = 0;
            int cur = 0;
            for(int i = 1; i < n; ++i) {
                int a = sa[i], b = sa[i - 1];
                if (pos[a] != pos[b] || pos[(a + k) % n] != pos[(b + k) % n]) ++cur;
                npos[a] = cur;
            }
            pos = npos;
            if(pos[sa[n - 1]] == n - 1) break;
        }

        // Construccion de LCP (Kasai): h[rank] = LCP(sa[rank], sa[rank-1])
        vector<int> h(n, 0);
        int k = 0;
        for(int i = 0; i < n - 1; ++i) {        // omitimos el sufijo sentinela al final
            int r = pos[i];
            if(r == 0) { k = 0; continue; }
            int j = sa[r - 1];
            while(i + k < n && j + k < n && s[i + k] == s[j + k]) ++k;
            h[r] = k;
            if (k) --k;
        }
        // Sparse table sobre h (tamano n)
        int LOG = 1;
        while((1 << LOG) <= n) ++LOG;
        sp.assign(LOG, vector<int>(n, 0));
        sp[0] = h;
        for(int lev = 1; lev < LOG; ++lev) {
            int len = 1 << lev;
            int half = len >> 1;
            for(int i = 0; i + len <= n; ++i) {
                sp[lev][i] = min(sp[lev - 1][i], sp[lev - 1][i + half]);
            }
        }
    }
    // LCP de sufijos que comienzan en l y r (indices de s)
    int lcp(int l, int r) const {
        if(l == r) return (n - 1) - l; // hasta la sentinela
        int rl = pos[l], rr = pos[r];
        if(rl > rr) swap(rl, rr);
        // RMQ en (rl+1 .. rr) de h
        int len = rr - rl;
        int lev = 31 - __builtin_clz(len);
        return min(sp[lev][rl + 1], sp[lev][rr - (1 << lev) + 1]);
    }
    // Acceso seguro: caracter del sufijo sa[i] desplazado j; si se pasa, devuelve un valor alto
    int at(int i, int j) const {
        int idx = sa[i] + j;
        return (idx < n) ? (int)(unsigned char)s[idx] : 256; // 256 > cualquier char
    }
    // Cuenta cuantas veces aparece t como prefijo de sufijos (i.e., ocurrencias en s)
    int count(const T& t) const {
        auto suffix_less_than_t = [&](int idx, const T& key) {
            int i = sa[idx];
            for(int k = 0; k < (int)key.size(); ++k) {
                int ci = (i + k < n) ? (int)(unsigned char)s[i + k] : 0;
                int ck = (int)(unsigned char)key[k];
                if(ci != ck) return ci < ck;
            }
            // key es prefijo del sufijo: sufijo >= key -> NO es menor
            return false;
        };
        auto t_less_than_suffix = [&](const T& key, int idx) {
            int i = sa[idx];
            for (int k = 0; k < (int)key.size(); ++k) {
                int ci = (i + k < n) ? (int)(unsigned char)s[i + k] : 0;
                int ck = (int)(unsigned char)key[k];
                if (ck != ci) return ck < ci;
            }
            // key agotado: key < sufijo (si el sufijo continua)
            return true;
        };
        int L = (int)(lower_bound(sa.begin(), sa.end(), t, [&](int idx, const T& key){
            return suffix_less_than_t(idx, key);
        }) - sa.begin());
        int R = (int)(upper_bound(sa.begin(), sa.end(), t, [&](const T& key, int idx){
            return t_less_than_suffix(key, idx);
        }) - sa.begin());

        // Evitar contar matches que caen en el sufijo sentinela
        if(L < n && sa[L] == n - 1) ++L;
        if(R <= n && R > 0 && sa[R - 1] == n - 1) --R;
        return max(0, R - L);
    }

    // Comparar substrings s[a.first..a.second] < s[b.first..b.second] lexicograficamente
    bool compare(pair<int,int> a, pair<int,int> b) const {
        int i = a.first, j = b.first;
        int lenA = a.second - a.first + 1;
        int lenB = b.second - b.first + 1;
        int common = lcp(i, j);
        if (common >= min(lenA, lenB)) {
            if (lenA != lenB) return lenA < lenB;
            return a < b;
        }
        // Mirar el siguiente caracter luego del LCP
        return (int)(unsigned char)s[i + common] < (int)(unsigned char)s[j + common];
    }
};

int main() {
    string s = "banana";
    SuffixArray<string> SA(s);
    // Contar "ana"
    cout << "count(\"ana\") = " << SA.count(string("ana")) << "\n"; // 2
    // LCP entre sufijos que comienzan en 1 ("anana") y 3 ("ana")
    cout << "lcp(1,3) = " << SA.lcp(1,3) << "\n"; // 3
    // Comparar substrings: "ban" (0..2) vs "ana" (1..3)
    cout << boolalpha;
    cout << "\"ban\" < \"ana\" ? " << SA.compare({0,2}, {1,3}) << "\n"; // false
    return 0;
}
