struct Node {
	map<char, int> next;
	bool end = false;
};

vector<Node> trie;//global
int currNode = 0;//global
int newNode() {
	trie.push_back(Node());
	return currNode++;
}

void add(string& s) {
	int pt = 0;
	for(int i = 0; i < s.size(); i++) {
    	if(!trie[pt].next.count(s[i])) {
            trie[pt].next[s[i]] = newNode();
    	}
    	pt = trie[pt].next[s[i]];
	}
	trie[pt].end = true;
}

void remove(string& s) {
	int pt = 0;
	for(int i = 0; i < s.size(); i++) {
    	if(!trie[pt].next.count(s[i])) {
        	return;
    	}
    	pt = trie[pt].next[s[i]];
	}
	trie[pt].end = false;
}

bool find(string& s) {
	int pt = 0;
	for(int i = 0; i < s.size(); i++) {
    	if(!trie[pt].next.count(s[i])) {
        	return false;
    	}
    	pt = trie[pt].next[s[i]];
	}
	return trie[pt].end;
}

void dfs(int pt = 0, string s = "") {
	if(trie[pt].end) {
    	cout << s << endl;
	} 
	for(auto i : trie[pt].next) {
    	s.push_back(i.first);
    	dfs(i.second, s);
    	s.pop_back();
	}
}

int main() {
	newNode(); // Inicializar el trie
	string s1 = "apple";
	string s3 = "banana"; add(s3);
	cout << "DFS del trie:" << endl;
	dfs();
	cout << "Encontrar 'apple': " << (find(s1) ? "Si" : "No") << endl;
	cout << "Encontrar 'banana': " << (find(s3) ? "Si" : "No") << endl;
    remove(s1);
}
