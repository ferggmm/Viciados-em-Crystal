/*Complejidad esperada: O(log⁡n) por operación; memoria O(n).
Mantén un multiset con inserciones, borrados y queries de orden (k-ésimo más pequeño).
Ejemplo: “Sistema de ranking de jugadores con inserción/eliminación y consulta de top-K”.*/
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int random(int l, int r) {
    return uniform_int_distribution<int>(l, r)(rng);
}

struct data {
    int sum;
    int prefix;
    int suffix;
    int ans;
   
    data() {
        sum = prefix = suffix = 0;
        ans = INT_MIN;
    }
   
    data(int sum, int prefix, int suffix, int ans) : sum(sum), prefix(prefix), suffix(suffix), ans(ans) {
       
    }
   
    data(int x) {
        prefix = suffix = ans = sum = x;
    };
   
    data operator + (const data &rhs) const {
        int new_ans = max(max(ans, rhs.ans), suffix + rhs.prefix);
        int new_prefix = max(prefix, sum + rhs.prefix);
        int new_suffix = max(rhs.suffix, rhs.sum + suffix);
        int new_sum = sum + rhs.sum;
        return data(new_sum, new_prefix, new_suffix, new_ans);
    }
};

struct node {
    int subtree_size; // implicit
    int value;
    data subtree_data;
    int priority;
    node* left;
    node* right;
    node(int x) {
        subtree_size = 1;
        value = x;
        subtree_data = data(x);
        priority = random(0, 1e9);
        left = right = nullptr;
    }
};

int subtree_size(node* t) {
    return t ? t -> subtree_size : 0;
}

data subtree_data(node* t) {
    if(t == nullptr) return data();
    return t -> subtree_data;
}

void update(node* t) {
    if(t) {
        // Update values according to children
        t -> subtree_data = subtree_data(t -> left) + data(t -> value) + subtree_data(t -> right);
        t -> subtree_size = subtree_size(t -> left) + 1 + subtree_size(t -> right);
    }
}

node* merge(node* l, node* r) {
    if(l == nullptr) return r;
    if(r == nullptr) return l;
    if(l -> priority > r -> priority) {
        l -> right = merge(l -> right, r);
        update(l);
        return l;
    }
    else {
        r -> left = merge(l, r -> left);
        update(r);
        return r;
    }
}

pair<node*, node*> split(node* t, int k, int add = 0) {
    if(t == nullptr) return {nullptr, nullptr};
    int cur_pos = add + subtree_size(t -> left) + 1;
    if(cur_pos <= k) {
        pair<node*, node*> p = split(t -> right, k, cur_pos);
        t -> right = p.first;
        update(t);
        return {t, p.second};
    }
    else {
        pair<node*, node*> p = split(t -> left, k, add);
        t -> left = p.second;
        update(t);
        return {p.first, t};
    }
}

int n;
int q;
node* T;

node* remove(node* t, int x) {
    pair<node*, node*> p = split(t, x);
    pair<node*, node*> p2 = split(p.first, x - 1);
    t = merge(p2.first, p.second);
    return t;
}

node* insert(node* t, int x, int y) {
    pair<node*, node*> p = split(t, x);
    pair<node*, node*> p2 = split(p.first, x - 1);
    t = merge(p2.first, merge(new node(y), merge(p2.second, p.second)));
    return t;
}

node* update(node* t, int x, int y) {
    pair<node*, node*> p = split(t, x);
    pair<node*, node*> p2 = split(p.first, x - 1);
    p2.second -> value = y;
    update(p2.second);
    t = merge(p2.first, merge(p2.second, p.second));
    return t;
}

node* query(node* t, int x, int y, int &res) {
    pair<node*, node*> p = split(t, y);
    pair<node*, node*> p2 = split(p.first, x - 1);
    res = p2.second -> subtree_data.ans;
    t = merge(p2.first, merge(p2.second, p.second));
    return t;
}

void DFS(node* t) {
    if(t == nullptr) return;
    DFS(t -> left);
    cout << t -> value << " ";
    DFS(t -> right);
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    cin >> n;
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        T = merge(T, new node(x));
    }
    cin >> q;
    for(int i = 0; i < q; i++) {
        char op;
        cin >> op;
        if(op == 'D') {
            int x;
            cin >> x;
            T = remove(T, x);
        }
        else if(op == 'I') {
            int x, y;
            cin >> x >> y;
            T = insert(T, x, y);
        }
        else if(op == 'R') {
            int x, y;
            cin >> x >> y;
            T = update(T, x, y);
        }
        else {
            int x, y;
            cin >> x >> y;
            int res;
            T = query(T, x, y, res);
            cout << res << '\n';
        }
    }
    return 0;
}

auto t = Treap::null->insert(5)->insert(3)->insert(7);
t = t->erase(5);