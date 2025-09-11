//Se dan N queries, cada query se compone de un string S y un String T, detecta todas las ocurrencias de S en T.
vector<int> zFunction(const string& s) {
	int n = s.size();
	vector<int> z(n);
	int l = 0, r = 0;
	for(int i = 1; i < n; i++) {
    		if(i < r) {z[i] = min(r - i, z[i - l]);}
    		while(i + z[i] < n && s[z[i]] == s[i + z[i]]) {z[i]++;}
    		if(i + z[i] > r) {
    			l = i;
        		r = i + z[i];}
	}
	return z;
}

vector<int> findOccurrences(const string& S, const string& T) {
	string combined = S + "#" + T; // Usa un delimitador '#'
	vector<int> z = zFunction(combined);
	vector<int> occurrences;
	int sLength = S.size();
	for(int i = sLength + 1; i < z.size(); i++) 
    		if(z[i] == sLength) occurrences.push_back(i - (sLength + 1)); // Ajustar el indice}
	return occurrences;
}

int main() {
	int N;
	cin >> N;
	for(int i = 0; i < N; i++) {
        string S, T;
      	cin >> S;
      	cin >> T;
      	vector<int> occurrences = findOccurrences(S, T);
 		cout << "Ocurrencias de '" << S << "' en '" << T << "': ";
    	if (occurrences.empty()) {cout << 0 << endl;} 
 		else {
        	for (int index : occurrences) {cout << index << " ";}
            cout << endl;
 		}
	}
	return 0;
}
