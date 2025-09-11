/*Construye el Eertree para un texto completo y luego permite consultas:
- palindromos distintos
- longitud maxima
- ocurrencias de un palindromo dado*/
struct PalTreeResult {
    Eertree tree;
};

PalTreeResult build_pal_tree(const string& text) {
    Eertree et((int)text.size());
    for(char c : text) et.extend(c);
    et.closeOccurrences();     // importante para tener t[v].occ totales
    return { std::move(et) };
}
