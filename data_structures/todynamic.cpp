/*Convierte una estructura de datos estática (Black-box con init/insert/query)
en una dinámica, usando “binomial merging”: cada inserción mezcla niveles.
Se usa para DS complicadas (convex hull, RMQ, etc.).*/
template<class Black, class T>
struct StaticDynamic {
  Black box[25];
  vector<T> st[25];

  void insert(T& x) {
    int p = 0;
    while (p < 25 && !st[p].empty()) p++;
    st[p].pb(x);
    fore (i, 0, p) {
      st[p].insert(st[p].end(), all(st[i]));
      box[i].clear(), st[i].clear();
    }
    for (auto y : st[p]) box[p].insert(y);
    box[p].init();
  }
};
// Black box multiset ejemplo
struct Black {
  multiset<int> s;
  void clear(){ s.clear(); }
  void insert(int x){ s.insert(x); }
  void init(){} // opcional
};

int main(){
  StaticDynamic<Black,int> SD;
  int x=5; SD.insert(x);
  int y=3; SD.insert(y);// ahora SD tiene niveles de estructuras
}

