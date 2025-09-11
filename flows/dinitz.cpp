struct Dinitz {
	int n, src, dst;
	vector<int> dist, q, work;
	struct edge { int to, rev; lli f, cap; };
	vector<vector<edge>> g;
 
	Dinitz(int x) : n(x), g(x), dist(x), q(x), work(x) {}
 
	void add_edge(int s, int t, lli cap) {
		g[s].pb({t, sz(g[t]), 0, cap});
		g[t].pb({s, sz(g[s])-1, 0, 0});
	}
	
	bool dinitz_bfs() {//dag
		fill(all(dist), -1); dist[src] = 0;
		int qt(0); q[qt++] = src;
		for(int qh = 0; qh < qt; ++qh) {//no fore
			int u = q[qh];
			fore(i,0,sz(g[u])-1) {//!!
				edge& e = g[u][i]; int v = e.to;
				if(dist[v] < 0 && e.f < e.cap) dist[v] = dist[u] + 1, q[qt++] = v;
			}
		}
		return dist[dst] >= 0;//!!
	}
 
	lli dinitz_dfs(int u, lli f) {
		if(u == dst) return f;
		for(int& i = work[u]; i < sz(g[u]); ++i) {
			edge& e = g[u][i];
			if(e.cap <= e.f) continue;
			int v = e.to;
			if(dist[v] == dist[u]+1) {
				lli df = dinitz_dfs(v, min(f,e.cap-e.f));
				if(df > 0) { e.f+=df; g[v][e.rev].f -= df; return df; }
			}
		}
		return 0;
	}
 
	lli max_flow(int sr, int ds) {
		src = sr, dst = ds;
		lli result = 0;
		while(dinitz_bfs()) {
			fill(all(work), 0);
			while(lli delta = dinitz_dfs(src, INF)) result+= delta;
		}
		return result;
	}
};