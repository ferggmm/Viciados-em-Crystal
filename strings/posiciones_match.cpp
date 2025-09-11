/*Devuelve los indices de finalizacion (r) de cada match (substring [r-n+1, r]).
Util si quieres saber donde ocurre cada coincidencia.*/
vector<int> kmp_match_positions(const string& text, const KmpAutomaton<string>& aut) {
    vector<int> pos;
    int state = 0, n = (int)aut.pat.size();
    for(int i = 0; i < (int)text.size(); ++i) {
        int c = text[i] - aut.base;
        if(c < 0 || c >= (int)aut[0].size()) {
            state = 0;
        } else {
            state = aut[state][c];
            if (state == n) pos.push_back(i); // match termina en i
        }
    }
    return pos;
}
