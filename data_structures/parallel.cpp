/*Resuelve Q queries que dependen de un prefijo de U updates haciendo una búsqueda binaria en paralelo sobre la respuesta (índice de update mínimo que la hace verdadera).
Complejidad: ~ O((U+Q)log⁡U⋅cost(can)).
Queries offline que dependen de prefijo de updates.
Statement típico:
Tienes un arreglo inicial y U updates. Para cada query pregunta “¿cuál es el menor índice de update donde cierta condición se cumple?”.
Ejemplo: “Primera vez que el valor en posición i ≥ X”.*/

int lo[QUERIES], hi[QUERIES];
queue<int> solve[UPDATES];
vector<Update> updates;
vector<Query> queries;

fore(it, 0, 1 + __lg(UPDATES)) {
  fore (i, 0, sz(queries))
    if (lo[i] != hi[i]) {
      int mid = (lo[i] + hi[i]) / 2;
      solve[mid].emplace(i);
    }
  fore(i, 0, sz(updates)) {
    // add the i-th update, we have a prefix of updates
    while (!solve[i].empty()) {
      int qi = solve[i].front();
      solve[i].pop();
      if (can(queries[qi]))
        hi[qi] = i;
      else
        lo[qi] = i + 1;
    }
  }
}
//inicializa lo=0, hi=U y define can(q) que pregunta con el prefijo aplicado.