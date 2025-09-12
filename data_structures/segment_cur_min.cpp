const lli INF = 1e18;
struct Segtree{
  #define mid (l + r) / 2
  #define left(u) (u + 1)
  #define right(u) (u + ((mid - l + 1) << 1))
  struct Node{
    lli s, mx, mn, count_min;
    Node(lli s = 0, lli mx = -INF, lli mn = INF, lli count_min=0): s(s), mx(mx), mn(mn), count_min(count_min){}
    Node operator + (const Node &n){
      Node res;
      res.s = s + n.s;
      res.mx = max(mx, n.mx);
      res.mn = min(mn, n.mn);
      if (mn == n.mn) {
        res.count_min = count_min + n.count_min;
      } else if (mn < n.mn) {
        res.count_min = count_min;
      } else {
        res.count_min = n.count_min;
      }
      return res;
    }
  };
  vector<Node> st;
  int n; 
  Segtree(int n): n(n), st(2 * n) {}
  
  void update(int u, int l, int r, int kth, lli val){ // O(logN)
    if(l == r){
      st[u].s = val;
      st[u].mx = val;
      st[u].mn = val;
      st[u].count_min = 1;
      return;
    }
    if(kth <= mid) update(left(u), l, mid, kth, val);
    else update(right(u), mid + 1, r, kth, val);
    st[u] = st[left(u)] + st[right(u)];
  }
  
  Node query(int u, int l, int r, int ll, int rr){ // O(logN)
    if(l > r or r < ll or l > rr) return Node();
    if(ll <= l and r <= rr) return st[u];
    return query(left(u), l, mid, ll, rr) + query(right(u), mid + 1, r, ll, rr);
  }
};

void solve(int n, int m){
    Segtree segmen(n);  
    fore(i, 0, n){
        int t; cin >> t;
        segmen.update(0, 0, n - 1, i, t);  
    }
    while(m--){  
        int a,l,r;
        cin>>a>>l>>r;
        if(a==1){
            segmen.update(0,0,n-1,l,r);
        }else{
            auto res = segmen.query(0,0,n-1,l,r-1);
            cout << res.count_min<<ENDL;
        }
    }
}

