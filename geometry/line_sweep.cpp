/*Detecta si existe alguna intersección entre segmentos en el plano (también te puede devolver el primer par que intersecta).
Complejidad: ordenar eventos O(nlog⁡n), cada inserción/borrado/vecino O(log⁡n) ⇒ total O((n+k)log⁡n), donde k = # cruces reportados (si los enumeras).*/
#include <bits/stdc++.h>
using namespace std;
struct Pt { long double x,y; };
struct Seg {
  int id;
  Pt a, b; // asumimos a.x <= b.x (si no, intercambiamos)
};
static long double EPS = 1e-12;
static long double curX; // x actual de la barrida (para ordenar en set)
// producto cruz
long double cross(Pt u, Pt v){ return u.x*v.y - u.y*v.x; }
Pt operator-(Pt a, Pt b){ return Pt{a.x-b.x, a.y-b.y}; }
// orientación
int sgn(long double v){ return (v<-EPS)?-1:(v>EPS?1:0); }
int orient(Pt a, Pt b, Pt c){ return sgn(cross(b-a, c-a)); }
// ¿c en el rectángulo (a,b)?
bool inBox(Pt a, Pt b, Pt c){
  return (min(a.x,b.x)-EPS <= c.x && c.x <= max(a.x,b.x)+EPS &&
          min(a.y,b.y)-EPS <= c.y && c.y <= max(a.y,b.y)+EPS);
}
// intersección segmento-segmento (tocarse cuenta)
bool segIntersect(const Seg& s, const Seg& t){
  Pt a=s.a, b=s.b, c=t.a, d=t.b;
  int o1 = orient(a,b,c), o2 = orient(a,b,d);
  int o3 = orient(c,d,a), o4 = orient(c,d,b);
  if (o1*o2<0 && o3*o4<0) return true; // cruce propio
  // casos colineales / tocar extremos
  if (o1==0 && inBox(a,b,c)) return true;
  if (o2==0 && inBox(a,b,d)) return true;
  if (o3==0 && inBox(c,d,a)) return true;
  if (o4==0 && inBox(c,d,b)) return true;
  return false;
}
// y del segmento en x = curX (interp. lineal)
long double yAtX(const Seg& s, long double x){
  if (fabsl(s.a.x - s.b.x) < EPS) return min(s.a.y, s.b.y); // vertical: usa y menor para orden estable
  long double t = (x - s.a.x) / (s.b.x - s.a.x);
  return s.a.y + t*(s.b.y - s.a.y);
}
// comparador para el set activo (por y en x actual, desempata por id)
struct ActiveCmp {
  const vector<Seg>* ref;
  ActiveCmp(const vector<Seg>* r=nullptr):ref(r){}
  bool operator()(int i, int j) const {
    if (i==j) return false;
    long double yi = yAtX((*ref)[i], curX);
    long double yj = yAtX((*ref)[j], curX);
    if (fabsl(yi - yj) > EPS) return yi < yj;
    return i < j;
  }
};
// eventos: (x, tipo, idSegmento)
// tipo: 0 = empieza, 1 = termina  (procesar starts antes que ends en misma x)
struct Event {
  long double x;
  int type, id;
  bool operator<(const Event& o) const {
    if (fabsl(x - o.x) > EPS) return x < o.x;
    return type < o.type; // start(0) antes que end(1)
  }
};
// chequea si s y su vecino v en el set se cruzan
bool neighborIntersect(int sId, const set<int,ActiveCmp>& S, const vector<Seg>& segs,
                       pair<int,int>& firstPair){
  auto it = S.find(sId);
  if (it==S.end()) return false;
  // vecino anterior
  if (it!=S.begin()){
    auto it2=prev(it);
    if (segIntersect(segs[*it2], segs[*it])){
      firstPair={*it2,*it};
      return true;
    }
  }
  // vecino siguiente
  auto it3=next(it);
  if (it3!=S.end()){
    if (segIntersect(segs[*it], segs[*it3])){
      firstPair={*it,*it3};
      return true;
    }
  }
  return false;
}
// devuelve true si hay alguna intersección; opcionalmente devuelve un par que cruza
bool sweepAnyIntersection(vector<Seg> segs, pair<int,int>* which = nullptr){
  int n = (int)segs.size();
  // normaliza extremos: a.x <= b.x
  for (auto& s:segs){
    if (s.b.x < s.a.x || (fabsl(s.b.x - s.a.x)<EPS && s.b.y < s.a.y)) swap(s.a, s.b);
  }

  vector<Event> ev; ev.reserve(2*n);
  for(int i=0;i<n;i++){
    ev.push_back({segs[i].a.x,0,i});
    ev.push_back({segs[i].b.x,1,i});
  }
  sort(ev.begin(), ev.end());

  set<int,ActiveCmp> S((ActiveCmp(&segs)));

  for (auto &e: ev){
    curX = e.x;
    int id = e.id;
    if (e.type==0){ // start
      auto it = S.insert(id).first;
      // check contra vecinos
      pair<int,int> pr;
      if (neighborIntersect(id,S,segs,pr)){
        if (which) *which = pr;
        return true;
      }
    }else{ // end
      auto it = S.find(id);
      if (it!=S.end()){
        // si quito id, sus vecinos se vuelven adyacentes: volver a checar
        auto itL = (it==S.begin()? S.end() : prev(it));
        auto itR = next(it);
        S.erase(it);
        if (itL!=S.end() && itR!=S.end()){
          if (segIntersect(segs[*itL], segs[*itR])){
            if (which) *which = {*itL, *itR};
            return true;
          }
        }
      }
    }
  }
  return false;
}

int main(){
  vector<Seg> segs = {
    {0, {0,0}, {4,4}},
    {1, {0,4}, {4,0}},
    {2, {5,5}, {6,6}}
  };
  pair<int,int> pr;
  bool ok = sweepAnyIntersection(segs, &pr);
  cout << (ok?"YES":"NO") << "\n";   // YES
  if (ok) cout << pr.first << " " << pr.second << "\n"; // e.g., 0 1
}

