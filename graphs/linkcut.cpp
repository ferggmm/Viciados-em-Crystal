/*Estructura dinámica de árboles con link/cut, LCA, path/subtree queries y updates sobre la arborescencia en línea.
Complejidad (amortizada): operaciones en O(log⁡N). Memoria O(N). 
Tienes nnn nodos inicialmente aislados. Debes procesar q operaciones:
link u v : enlaza u como hijo (o en el mismo árbol) de v (no forma ciclos).
cut u v : corta la arista entre u y v (existe).
set u x : asigna valor x al nodo u.
sum u v : imprime la suma de valores en el camino u<->v.*/
struct LinkCut {
  struct Node {
    Node *left{0}, *right{0}, *par{0};
    bool rev = 0;
    int sz = 1;
    int sub = 0, vsub = 0; // subtree
    lli path = 0; // path
    lli self = 0; // node info

    void push() {
      if(rev) {
        swap(left, right);
        if(left)
          left->rev ^= 1;
        if(right)
          right->rev ^= 1;
        rev = 0;
      }
    }

    void pull() {
      sz = 1;
      sub = vsub + self;
      path = self;
      if(left) {
        sz += left->sz;
        sub += left->sub;
        path += left->path;
      }
      if(right) {
        sz += right->sz;
        sub += right->sub;
        path += right->path;
      }
    }

    void addVsub(Node* v, lli add) {
      if(v)
        vsub += 1LL * add * v->sub;
    }
  };

  vector<Node> a;
  LinkCut(int n = 1) : a(n) {}

  void splay(Node* u) {
    auto assign = [&](Node* u, Node* v, int d) {
      if(v)
        v->par = u;
      if(d >= 0)
        (d == 0 ? u->left : u->right) = v;
    };
    auto dir = [&](Node* u) {
      if(!u->par)
        return -1;
      return u->par->left == u ? 0 : (u->par->right == u ? 1 : -1);
    };
    auto rotate = [&](Node* u) {
      Node *p = u->par, *g = p->par;
      int d = dir(u);
      assign(p, d ? u->left : u->right, d);
      assign(g, u, dir(p));
      assign(u, p, !d);
      p->pull(), u->pull();
    };
    while(~dir(u)) {
      Node *p = u->par, *g = p->par;
      if(~dir(p))
        g->push();
      p->push(), u->push();
      if(~dir(p))
        rotate(dir(p) == dir(u) ? p : u);
      rotate(u);
    }
    u->push(), u->pull();
  }

  void access(int u) {
    Node* last = NULL;
    for (Node* x = &a[u]; x; last = x, x = x->par) {
      splay(x);
      x->addVsub(x->right, +1);
      x->right = last;
      x->addVsub(x->right, -1);
      x->pull();
    }
    splay(&a[u]);
  }

  void reroot(int u) {
    access(u);
    a[u].rev ^= 1;
  }

  void link(int u, int v) {
    reroot(v), access(u);
    a[u].addVsub(v, +1);
    a[v].par = &a[u];
    a[u].pull();
  }

  void cut(int u, int v) {
    reroot(v), access(u);
    a[u].left = a[v].par = NULL;
    a[u].pull();
  }

  int lca(int u, int v) {
    if(u == v)
      return u;
    access(u), access(v);
    if(!a[u].par)
      return -1;
    return splay(&a[u]), a[u].par ? -1 : u;
  }
  int depth(int u) {
    access(u);
    return a[u].left ? a[u].left->sz : 0;
  }
  // get k-th parent on path to root
  int ancestor(int u, int k) {
    k = depth(u) - k;
    assert(k >= 0);
    for(;; a[u].push()) {
      int sz = a[u].left->sz;
      if(sz == k)
        return access(u), u;
      if (sz < k)
        k -= sz + 1, u = u->ch[1];
      else
        u = u->ch[0];
    }
    assert(0);
  }

  lli queryPath(int u, int v) {
    reroot(u), access(v);
    return a[v].path;
  }

  lli querySubtree(int u, int x) {
    // query subtree of u, x is outside
    reroot(x), access(u);
    return a[u].vsub + a[u].self;
  }

  void update(int u, lli val) {
    access(u);
    a[u].self = val;
    a[u].pull();
  }

  Node& operator[](int u) {
    return a[u];
  }
};

const int N = 200005;
vector<int> graph[N];
int n=7, q=5;
// --- Pega aquí tus globals/funciones de LCA.cpp ---
// par[LogN][N], depth[], init(root), lca(u,v), dist(u,v)
int main() {
  // Grafo del ejemplo
  auto add=[&](int u,int v){ graph[u].push_back(v); graph[v].push_back(u); };
  add(1,2); add(1,3); add(2,4); add(2,5); add(3,6); add(6,7);
  // Inicializa LCA
  // por ejemplo: depth[1]=0; par[0][1]=1; init(1);    (según tu implementación)
  depth[1]=0; par[0][1]=1; init(1);

  vector<pair<int,int>> qs = {{4,5},{4,6},{7,5},{2,6},{3,7}};
  for(auto [u,v]:qs) cout << lca(u,v) << "\n";
  return 0;
}

int n = 6;
// --- Pega aquí tu struct LinkCut (con link/cut/update/queryPath/lca/...) ---
extern struct LinkCut {
  // tu implementación
  LinkCut(int n=1);
  void link(int u,int v);
  void cut(int u,int v);
  void update(int u, long long val);
  long long queryPath(int u,int v);
  int lca(int u,int v);
} lct;


int main() {
  LinkCut lct(n+1);
  // link 1-2-3
  lct.link(1,2);
  lct.link(2,3);
  // set valores
  lct.update(2,5);
  lct.update(3,7);
  cout << lct.queryPath(1,3) << "\n"; // 12
  // link 4-2
  lct.link(4,2);
  cout << lct.queryPath(4,3) << "\n"; // 12
  // cut 2-3
  lct.cut(2,3);
  // ahora 4 y 3 no conectan (si tu convención es 0 para “no conectado”):
  cout << lct.queryPath(4,3) << "\n"; // 0 (o -1 si así lo definiste)
  return 0;
}
