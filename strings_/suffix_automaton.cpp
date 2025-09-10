/*Suffix Automaton (SAM)
- Construccion online O(n).
- Permite: contar substrings distintos, k-esimo substring lex, ocurrencias,
  LCS con otra cadena, posicion mas a la izquierda, etc.
Notas:
- Cada estado tiene:
  len      : longitud del camino mas largo que lo alcanza
  link     : suffix link
  next     : transiciones por caracter
  occ      : # de ocurrencias (tras propagar)
  firstpos : ultima posicion (indice de fin) de alguna ocurrencia; sirve para "leftmost"*/
struct SuffixAutomaton {
    struct Node {
        int link = -1;
        int len  = 0;
        long long occ = 0;                 // 1 para estados nuevos; 0 para clones
        int firstpos = -1;                 // indice de fin de una ocurrencia
        map<char,int> next;                // transiciones
    };

    vector<Node> st;
    int last;

    SuffixAutomaton(int n = 1) {
        st.reserve(max(2, 2*n));
        st.push_back(Node());              // estado 0: raiz
        last = 0;
    }

    void extend(char c) {
        int cur = (int)st.size();
        st.push_back(Node());
        st[cur].len = st[last].len + 1;
        st[cur].occ = 1;
        st[cur].firstpos = st[cur].len - 1;

        int p = last;
        while(p != -1 && !st[p].next.count(c)) {
            st[p].next[c] = cur;
            p = st[p].link;
        }
        if(p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = (int)st.size();
                st.push_back(st[q]);               // copia
                st[clone].len = st[p].len + 1;
                st[clone].occ = 0;                 // clones no aportan ocurrencias directas
                // firstpos del clone = del q

                while(p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }
    // Propaga ocurrencias por suffix links (de mayor len a menor len)
    void propagateOccurrences() {
        vector<int> order(st.size());
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b){ return st[a].len > st[b].len; });
        for(int v : order) {
            int l = st[v].link;
            if(l >= 0) st[l].occ += st[v].occ;
        }
    }
    // DP para contar substrings distintos: dp[v] = SUM_{(v->u)} (1 + dp[u])
    // Se usa en kthSubstring; llamar una sola vez tras construir.
    vector<long long> dpDistinct;  // -1 = no calculado
    long long dfsDistinct(int v) {
        long long &res = dpDistinct[v];
        if(res != -1) return res;
        res = 0;
        for(auto &kv : st[v].next) {
            int u = kv.second;
            res += 1 + dfsDistinct(u);
        }
        return res;
    }
    void buildDistinctDP() {
        dpDistinct.assign(st.size(), -1);
        dfsDistinct(0);
    }
    // k-esimo substring distinto en orden lexicografico (1-indexado)
    // Requiere buildDistinctDP() llamado antes.
    string kthSubstring(long long k) const {
        string out;
        int v = 0;
        while(k > 0) {
            // recorre transiciones en orden lexicografico (map ya esta ordenado)
            bool advanced = false;
            for(auto &kv : st[v].next) {
                char c = kv.first;
                int u = kv.second;
                long long cnt = 1 + dpDistinct[u]; // substrings que empiezan con este c desde v
                if(k <= cnt) {
                    out.push_back(c);
                    --k;
                    if(k == 0) return out;
                    v = u;
                    advanced = true;
                    break;
                } else {
                    k -= cnt;
                }
            }
            if(!advanced) break; // k fuera de rango
        }
        return out; // vacio si k > #substr distintos
    }
    // Ocurrencias del patron p (despues de propagateOccurrences)
    long long occurences(const string& p) const {
        int v = 0;
        for(char c : p) {
            auto it = st[v].next.find(c);
            if(it == st[v].next.end()) return 0;
            v = it->second;
        }
        return st[v].occ;
    }
    // Longest Common Substring con otra cadena t
    int longestCommonSubstring(const string& t) const {
        int v = 0, l = 0, best = 0;
        for(char c : t) {
            while(v && !st[v].next.count(c)) {
                v = st[v].link;
                l = st[v].len;
            }
            auto it = st[v].next.find(c);
            if(it != st[v].next.end()) {
                v = it->second;
                l++;
            }
            best = max(best, l);
        }
        return best;
    }
    // Posicion mas a la izquierda de la primera ocurrencia de p
    // Devuelve -1 si no aparece. Usa firstpos (indice fin) => inicio = firstpos - |p| + 1
    int leftmost(const string& p) const {
        int v = 0;
        for(char c : p) {
            auto it = st[v].next.find(c);
            if(it == st[v].next.end()) return -1;
            v = it->second;
        }
        return st[v].firstpos - (int)p.size() + 1;
    }
    // Minimo shift ciclico (requiere haber construido el SAM sobre s+s y no cruzar separador)
    // Recorre siempre la transicion lexicograficamente menor durante n pasos.
    string smallestCyclicShift(int n) const {
        string res;
        int v = 0;
        for(int i = 0; i < n; ++i) {
            if(st[v].next.empty()) break;
            auto it = st[v].next.begin(); // menor caracter disponible
            char c = it->first;
            v = it->second;
            res.push_back(c);
        }
        return res;
    }
};

int main() {
    string s = "ababa";
    SuffixAutomaton sam((int)s.size());
    for(char c : s) sam.extend(c);
    // 1) Ocurrencias
    sam.propagateOccurrences();
    cout << "occ(\"aba\") = " << sam.occurences(string("aba")) << "\n"; // 2
    // 2) Substrings distintos y k-esimo substring
    sam.buildDistinctDP();
    long long totalDistinct = sam.dpDistinct[0];
    cout << "distinct substrings = " << totalDistinct << "\n";
    cout << "kth (k=3) = " << sam.kthSubstring(3) << "\n";
    // 3) LCS con otra cadena
    cout << "LCS with \"baba\" = " << sam.longestCommonSubstring(string("baba")) << "\n";
    // 4) Leftmost ocurrencia
    cout << "leftmost(\"aba\") = " << sam.leftmost(string("aba")) << "\n";
    return 0;
}
