struct DSU{
    private:
        //dsu 1-indexado, linking index
        std::vector<int> p, idx;
        int hw; //cantidad de ds
    public:
        DSU(int N) : p(N+1), idx(N+1), hw(N){
            std::iota(p.begin(), p.end(), 0);
            std::mt19937 rng(std::chrono::steady_clock::now().time_since_epoch().count());
            std::generate(idx.begin(), idx.end(), [&]() { return rng();} );
        }
        
    int find(int i) { return (p[i] == i) ? i : p[i] = find(p[i]); }
    bool isSameSet(int i, int j){ return find(i) == find(j); }
    int numDSU() { return hw; }
    
    bool merge(int i, int j) {
        i = find(i), j = find(j);
        if(i != j){
            if(idx[i] < idx[j]) //más probable que un indice mayor quede como parent
                std::swap(i, j);
            p[j] = i;
            --hw;
            return 1;
        }
        return 0;
    }
};


