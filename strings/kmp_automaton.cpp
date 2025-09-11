/* KMP Automaton (O(n * ALPHA))
Construye un automata de fallbacks para un patron 'pat'
- Estados: 0..n (n = pat.size()), el estado n es "match completo".
- nxt[i][c]: proximo estado al leer el caracter con indice c (c = ch - 'a') desde el estado i.
Requisitos:
- Alfabeto mapeado a ondices [0..ALPHA-1] mediante (ch - 'a').
- Si hay caracteres fuera del alfabeto, debes decidir como tratarlos al ejecutar (e.g., resetear a 0).*/

template <class T>
vector<int> lps(const T& s) {
    int n = (int)s.size();
    vector<int> p(n, 0);
    for(int i = 1; i < n; ++i) {
        int j = p[i - 1];
        while(j > 0 && s[i] != s[j]) j = p[j - 1];
        if(s[i] == s[j]) ++j;
        p[i] = j;
    }
    return p;
}

template <class T, int ALPHA = 26>
struct KmpAutomaton : vector<vector<int>> {
    int n;         // longitud del patron
    char base;     // 'a' por defecto
    T pat;         // patron

    KmpAutomaton() : n(0), base('a') {}

    // Construye el automata a partir de `s` y base 'a' (puedes cambiar base si quieres otro mapeo)
    KmpAutomaton(const T& s, char base_char = 'a') : n((int)s.size()), base(base_char), pat(s) {
        // nxt tendra n+1 estados (0..n)
        this->assign(n + 1, vector<int>(ALPHA, 0));

        if (n == 0) return;
        vector<int> p = lps(pat);

        // Estado 0
        (*this)[0][pat[0] - base] = 1;

        // Estados 1..n-1
        for (int i = 1; i < n; ++i) {
            for (int c = 0; c < ALPHA; ++c) {
                (*this)[i][c] = (pat[i] - base == c) ? i + 1 : (*this)[p[i - 1]][c];
            }
        }

        // Estado n (match completo): hereda transiciones desde el fallback de n-1
        for (int c = 0; c < ALPHA; ++c) {
            (*this)[n][c] = (*this)[p[n - 1]][c];
        }
    }
};

int main() {
    string pat = "aba";
    string txt = "abacabaaba";

    KmpAutomaton<string> aut(pat); // ALPHA=26, base='a' por defecto

    int cnt = kmp_count_matches(txt, aut);
    auto ends = kmp_match_positions(txt, aut);

    cout << "Matches: " << cnt << "\n";
    cout << "End positions: ";
    for (int r : ends) cout << r << " ";
    cout << "\n";
    return 0;
}
