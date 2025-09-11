/*Aho-Corasick (O(sum |pat| + |texto|))
Estructura para buscar multiples patrones a la vez.

Node:
- link : sufijo propio mas largo (fallback)
- up   : siguiente nodo terminal por la cadena de links (o 0 si no hay)
- cnt  : cuantos patrones terminan exactamente en este nodo
- isWord: 1 si este nodo es terminal (termina algun patron)
- next : transiciones por caracter
Uso:
1) insert(patron)
2) pushLinks()
3) match(texto)  -> devuelve el total de matches (incluye solapados)*/
struct AhoCorasick {
    struct Node {
        int link = 0, up = 0;
        int cnt = 0, isWord = 0;
        map<char, int> next;
    };
    vector<Node> trie;
    AhoCorasick(int n = 1) {
        trie.reserve(max(1, n));
        newNode();              // raiz = 0
    }

    int newNode() {
        trie.push_back(Node());
        return (int)trie.size() - 1;
    }

    void insert(const string& s, int u = 0) {
        for(char c : s) {
            if(!trie[u].next.count(c))
                trie[u].next[c] = newNode();
            u = trie[u].next[c];
        }
        trie[u].cnt++;
        trie[u].isWord = 1;
    }

    int nextState(int u, char c) const {
        while(u && !trie[u].next.count(c)) u = trie[u].link;
        auto it = trie[u].next.find(c);
        return (it == trie[u].next.end()) ? 0 : it->second;
    }

    void pushLinks() {
        queue<int> qu;
        qu.push(0);
        while(!qu.empty()) {
            int u = qu.front(); qu.pop();
            for(auto& kv : trie[u].next) {
                char c = kv.first; int v = kv.second;
                int l = trie[v].link = (u ? nextState(trie[u].link, c) : 0);
                trie[v].cnt += trie[l].cnt;
                trie[v].up = trie[l].isWord ? l : trie[l].up;
                qu.push(v);
            }
        }
    }

    template <class F>
    void goUp(int u, F f) const {
        for(; u != 0; u = trie[u].up) f(u);
    }

    int match(const string& s, int u = 0) const {
        int ans = 0;
        for(char c : s) {
            u = nextState(u, c);
            ans += trie[u].cnt;          // suma patrones que terminan aqui (acumulados)
        }
        return ans;
    }

    Node& operator[](int u) { return trie[u]; }
    const Node& operator[](int u) const { return trie[u]; }
};

int main() {
    AhoCorasick ac;
    vector<string> pats = {"aba", "ba", "aa"};
    for(auto& p : pats) ac.insert(p);
    ac.pushLinks();

    string txt = "ababaaba";
    cout << "Total matches = " << ac.match(txt) << "\n";  // cuenta total (solapados)
    return 0;
}