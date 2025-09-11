struct Edge { 
    ll u, v, w, id;
    bool operator< (const Edge &o) const {
        return w < o.w;
    }
};

int main () {
    lli n, m;
    cin >> n >> m;
    vector<Edge> ve(m);
    lli c = 0;
    for(auto &[u, v, w, id] : ve) {
        cin >> u >> v >> w; 
        id = c++;
    }
    sort(ve.begin(), ve.end());
    DSU dsu(n);
    lli ans = 0;
    vi rec; 
    for(auto [u, v, w, id] : ve) {
        if (!dsu.join(u, v)) continue;
        ans += w;
        rec.push_back(id); 
    }
    cout << ans << '\n'; 
    for(lli i : rec) cout << i << ' '; 
    cout << '\n';
    return 0;
}
