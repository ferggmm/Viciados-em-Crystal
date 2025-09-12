/*Implementa el algoritmo de Mo: ordena queries offline por bloques para responder en O((N+Q)sqrt N) sobre
arreglos. Usado en conteos de frecuencias, problemas de “add/remove element”.*/
struct Query {
  int l, r, i;
};

vector<Query> queries;

const int BLOCK = sqrt(N);
sort(all(queries), [&](Query& a, Query& b) {
  const int ga = a.l / BLOCK, gb = b.l / BLOCK;
  if (ga == gb)
    return a.r < b.r;
  return ga < gb;
});

int l = queries[0].l, r = l - 1;
for (auto& q : queries) {
  while (r < q.r) add(++r);
  while (r > q.r) rem(r--);
  while (l < q.l) rem(l++);
  while (l > q.l) add(--l);
  ans[q.i] = solve();
}

int main() {
  int n=5; vector<int> a={1,2,1,3,2};
  vector<Query> qs={{1,3,0},{0,4,1}};
  // define add(idx), rem(idx), solve() según problema. Ordena con Mo y ejecuta
}
