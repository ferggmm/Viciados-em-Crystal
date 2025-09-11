/*Si necesitas saber que patron coincidio y donde, agrega un vector<int> out por nodo con los IDs de patrones que
terminan ahi.
Aho-Corasick con IDs de patron:
- insert(pattern, id) guarda id en out del nodo terminal.
- match_with_positions(text) devuelve (pos_fin, pattern_id) para cada match.
*/
struct AhoWithIDs {
    struct Node {
        int link = 0, up = 0;
        map<char, int> next;
        vector<int> out;    // ids de patrones que terminan en este nodo
    };
    vector<Node> trie;

    AhoWithIDs(int n = 1) { trie.reserve(max(1, n)); newNode(); }

    int newNode() { trie.push_back(Node()); return (int)trie.size() - 1; }

    void insert(const string& s, int id, int u = 0) {
        for(char c : s) {
            if(!trie[u].next.count(c)) trie[u].next[c] = newNode();
            u = trie[u].next[c];
        }
        trie[u].out.push_back(id);
    }

    int nextState(int u, char c) const {
        while(u && !trie[u].next.count(c)) u = trie[u].link;
        auto it = trie[u].next.find(c);
        return (it == trie[u].next.end()) ? 0 : it->second;
    }

    void pushLinks() {
        queue<int> q; q.push(0);
        while(!q.empty()) {
            int u = q.front(); q.pop();
            for(auto& kv : trie[u].next) {
                char c = kv.first; int v = kv.second;
                int l = trie[v].link = (u ? nextState(trie[u].link, c) : 0);
                // up enlace al siguiente terminal en la cadena
                trie[v].up = !trie[l].out.empty() ? l : trie[l].up;
                q.push(v);
            }
        }
    }

    // Recorre up para emitir todos los patrones que terminan en u
    template <class Emit>
    void emitAll(int u, int pos, Emit emit) const {
        for(int x = u; x != 0; x = trie[x].up) {
            for(int id : trie[x].out) emit(pos, id);
        }
    }

    // Devuelve (posicion_final, id_patron) por cada match
    vector<pair<int,int>> match_with_positions(const string& s) const {
        vector<pair<int,int>> ans;
        int u = 0;
        for(int i = 0; i < (int)s.size(); ++i) {
            u = nextState(u, s[i]);
            emitAll(u, i, [&](int pos, int id){ ans.emplace_back(pos, id); });
        }
        return ans;
    }
};

int main() {
    AhoWithIDs ac;
    vector<string> pats = {"aba", "ba", "aa"};
    for(int id = 0; id < (int)pats.size(); ++id) ac.insert(pats[id], id);
    ac.pushLinks();

    string txt = "ababaaba";
    auto res = ac.match_with_positions(txt);
    for(auto [pos, id] : res)
        cout << "pattern #" << id << " ends at " << pos << "\n";
    return 0;
}
