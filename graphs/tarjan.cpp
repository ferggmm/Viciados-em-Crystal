// MAXN: max number of nodes or 2 * max number of variables (2SAT)
bool truth[MAXN]; // truth[cmp[i]]=value of variable i (2SAT)
int nvar;int neg(int x){return MAXN-1-x;} // (2SAT)
int nidx, cmp[MAXN], lw[MAXN], idx[MAXN], scc; // cmp - 1, idx 0
stack<int> st;
vector<int> AL[MAXN];

void tar(int u) {
    lw[u]=idx[u] = ++nidx;
    st.push(u); cmp[u] = -2;
    for(lli& v : AL[u]) 
        if(!idx[v] || cmp[v] == -2) {
            if(!idx[v]) tar(v);
            lw[u] = min(lw[u], lw[v]);
        }
    
    if(lw[u] == idx[u]) {
        int v, h(-1);
        do {
            v = st.top();st.pop();cmp[v]=scc;if(min(v,neg(v))<nvar)h=v;
        } while(v != u);    
        if(h!=-1) truth[scc]=(cmp[neg(h)]<0);
        ++scc;
		
    }
}

void dscc() {
    nidx = scc = 0;
    memset(idx,0,sizeof(idx));
	memset(cmp,-1,sizeof(cmp));
	fore(i,0,n-1)if(!idx[i]) tar(i);
}
//cmp de componente, -2 cuando esta en pila el nodo, idx es visitados y también como indice único de la dfs que le tocó al nodo

void addor(int a, int b) {  AL[neg(a)].pb(b);AL[neg(b)].pb(a); }

bool satisf(int _nvar) {
    nvar = _nvar;n = MAXN;dscc();
    fore(i,0,nvar-1) if(cmp[i] == cmp[neg(i)]) return false;
    return true;
}
