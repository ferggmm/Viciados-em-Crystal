template<class T, class U> inline bool chmin(T &x, const U& y) { return y < x ? x = y, 1 : 0; }

bool vis[100001];
void djk(vector<vector<pii>> &G, int s) {
	vi ans(sz(G), 1e17);
	ans[s] = 0;
	auto cmp = [&](int i, int j) { return ans[i] > ans[j]; };
	priority_queue<int, vector<int>, decltype(cmp)> pq(cmp);
	pq.push(s);
	par[s] = s;
	while(!pq.empty()) {
		auto u = pq.top(); pq.pop();
		if(vis[u]) continue;
		vis[u] = 1;
		for(auto v : G[u]) 
			if(chmin(ans[v.ff], ans[u] + v.ss)) {
				pq.push(v.ff);
				vis[v.ff] = 0;
				par[v.ff] = u;
			}
		}
}