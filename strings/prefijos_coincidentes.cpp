int main() {
	string s = "ababc";
	vector<int> z = zFunction(s);
	cout << "Cadena: " << s << endl;
	cout << "Array Z: ";
	for(int i = 0; i < z.size(); i++) {
    	cout << z[i] << " ";
	}
	cout << endl;
	return 0;
}
//extra:
//ceil(2.3) retorna 3
//ceil(4.0) retorna 4
//ceil(-1.2) retorna -1
//ceil(-2.8) retorna -2
