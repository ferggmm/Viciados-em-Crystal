/*
Cuenta ocurrencias de t en s usando el SuffixArray (busqueda binaria en SA).
Devuelve el numero de apariciones (posibles solapadas).
*/
int count_in_text(const string& text, const string& pattern) {
    SuffixArray<string> SA(text);
    return SA.count(pattern);
}
