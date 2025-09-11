/* Eertree (Palindromic Tree) - O(n)
Estructura que almacena TODOS los palindromos distintos de un string a medida que se
extiende caracter por caracter. Cada nodo representa un palindromo distinto.

Nodos especiales (raices):
- nodeOdd:  len = -1  (palindromo "imaginario")
- nodeEven: len =  0  (palindromo vacio)
Ambas raices facilitan los saltos por suffix links.

Campos por nodo:
- len   : longitud del paindromo
- link  : suffix link al palindromo palindromico propio mas largo (fallback)
- next  : transiciones por caracter c -> palindromo "c + P + c"
- occ   : apariciones totales de ese palindromo (tras propagar)

Uso:
- Llama a extend(c) por cada caracter del texto.
- Luego llama a closeOccurrences() para propagar conteos por suffix links.*/
struct Eertree {
    struct Node {
        int link = 0;
        int len  = 0;
        long long occ = 0;               // conteo de apariciones (tras closeOccurrences)
        map<char, int> next;             // transiciones por caracter
    };

    vector<Node> t;                       // nodos del arbol
    string s;                             // string procesado con sentinela inicial
    int last;                             // ultimo nodo activo (palindromo que termina en s.back())
    int nodeOdd, nodeEven;                // indices de raices

    Eertree(int reserve_n = 1) {
        t.reserve(max(4, reserve_n + 4));
        s = string(1, '#');               // sentinela que no aparece en el texto
        nodeOdd  = newNode();             // idx 0
        nodeEven = newNode();             // idx 1
        t[nodeOdd].len  = -1;             t[nodeOdd].link  = nodeOdd;
        t[nodeEven].len =  0;             t[nodeEven].link = nodeOdd;
        last = nodeEven;
    }

    // Agrega un nodo vacio y devuelve su indice
    int newNode() {
        t.push_back(Node());
        return (int)t.size() - 1;
    }

    // Sube por suffix links hasta que s[ n - len[u] - 2 ] == s.back()
    int getLink(int u) const {
        int n = (int)s.size();
        while(true) {
            int L = t[u].len;
            if(n - L - 2 >= 0 && s[n - L - 2] == s.back()) return u;
            u = t[u].link;
        }
    }

    // Extiende con un caracter c (anadir al final del texto)
    void extend(char c) {
        s.push_back(c);
        int u = getLink(last);

        if(!t[u].next.count(c)) {
            int v = newNode();
            t[v].len = t[u].len + 2;

            if(t[v].len == 1) {
                t[v].link = nodeEven;    // "c"
            } else {
                int w = getLink(t[u].link);
                t[v].link = t[w].next[c];
            }
            t[u].next[c] = v;
        }

        last = t[u].next[c];
        t[last].occ++;                    // contamos ocurrencia de este palindromo
    }

    // Propaga ocurrencias de palindromos largos hacia sus suffix links (mas cortos)
    // Debe llamarse una vez al final.
    void closeOccurrences() {
        // Ordenar nodos por longitud descendente y acumular
        vector<int> order((int)t.size());
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b){ return t[a].len > t[b].len; });
        for(int v : order) {
            if(v == nodeOdd || v == nodeEven) continue;
            t[t[v].link].occ += t[v].occ;
        }
    }

    // Numero de palindromos distintos del texto
    int distinctPalindromes() const {
        // total de nodos menos las dos raices
        return max(0, (int)t.size() - 2);
    }

    // Longitud del palindromo maximo
    int longestPalindromeLen() const {
        int best = 0;
        for(const auto& nd : t) best = max(best, nd.len);
        return best;
    }

    // Ocurrencias de un palindromo dado P (asumiendo P es palindromo).
    // Recorre transiciones "c + P + c" leyendo P de izquierda a derecha.
    // Si P no esta en el arbol, devuelve 0.
    long long occurrencesOf(const string& P) const {
        int u = nodeEven; // empezar desde palindromo vacio
        for(char c : P) {
            auto it = t[u].next.find(c);
            if(it == t[u].next.end()) return 0;
            u = it->second;
        }
        return t[u].occ;
    }
};
int main() {
    string s = "abacaba";
    auto res = build_pal_tree(s);
    auto& et = res.tree;

    cout << "Palindromos distintos: " << et.distinctPalindromes() << "\n";
    cout << "Longest palindrome len: " << et.longestPalindromeLen() << "\n";

    cout << "occurrencesOf(\"aba\") = " << et.occurrencesOf(string("aba")) << "\n"; // 2
    cout << "occurrencesOf(\"aca\") = " << et.occurrencesOf(string("aca")) << "\n"; // 1
    cout << "occurrencesOf(\"abba\")= " << et.occurrencesOf(string("abba")) << "\n"; // 0
    return 0;
}
