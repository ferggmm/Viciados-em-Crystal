/*Cuenta cuantas veces aparece `pat` en `text` usando el automata KMP.
- Caracteres fuera del alfabeto ('a'..'a'+ALPHA-1) reinician al estado 0 por simplicidad.*/
int kmp_count_matches(const string& text, const KmpAutomaton<string>& aut) {
    int state = 0, cnt = 0;
    int n = (int)aut.pat.size();
    for (char ch : text) {
        int c = ch - aut.base;
        if (c < 0 || c >= (int)aut[0].size()) {
            state = 0;                 // fuera del alfabeto -> reinicio
        } else {
            state = aut[state][c];     // transicion
            if (state == n) cnt++;     // llego al estado "match completo"
        }
    }
    return cnt;
}
