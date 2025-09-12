int main()
{
	int n=0,m=0;
	cin>>n;
 
	int K = 20;
	int st[K + 1][n];
	vector<int> lista(n);
	fore(i,0,n)cin>>lista[i];

	std::copy(lista.begin(), lista.end(), st[0]);
 
	for (int i = 1; i <= K; i++){
    	for (int j = 0; j + (1 << i) <= n; j++){
            st[i][j] = min(st[i - 1][j], st[i - 1][j + (1 << (i - 1))]);
    	}
	}
	cin>>m;
	fore(j,0,m){
    	int R,L;
    	cin>>L>>R;
    	int i = log2(R - L + 1);
    	cout<<min(st[i][L], st[i][R - (1 << i) + 1]);
    	cout<<ENDL;
	}
	return 0;
}
