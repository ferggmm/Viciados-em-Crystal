struct Hash : array<int, 2> {  // Representa un hash con dos componentes (base doble)
    static constexpr array<int, 2> mod = {1070777777, 1070777777}; // Los dos modulos grandes
    #define oper(op)                                     
    friend Hash operator op(Hash a, Hash b) {          
        fore (i, 0, sz(a))                               
        a[i] = (1LL * a[i] op b[i] + mod[i]) % mod[i]; 
        return a;                                        
    }
    oper(+) oper(-) oper(*) // Definimos suma, resta, multiplicacion de Hashes
    } pw[N], ipw[N]; // Potencias de base y sus inversas para normalizar hashes

struct Hashing {
    vector<Hash> h; // h[i] = hash del prefijo s[0..i-1]
    static void init() {
        pw[0] = ipw[0] = {1, 1}; // base^0 = 1
        Hash base = {12367453, 14567893}; // base para el hashing
        Hash inv = {::inv(base[0], base.mod[0]), ::inv(base[1], base.mod[1])}; // inversos modulares
        fore(i, 1, N) {
            pw[i] = pw[i - 1] * base;     // base^i
            ipw[i] = ipw[i - 1] * inv;    // (base^i)^(-1)
        }
    }

  Hashing(string& s) : h(sz(s) + 1) {
    fore(i, 0, sz(s)) {
      int x = s[i] - 'a' + 1; // convierte cada letra a un numero (a = 1, b = 2, ...)
      h[i + 1] = h[i] + pw[i] * Hash{x, x}; // hash del prefijo s[0..i]
    }
  }

  Hash query(int l, int r) {
    return (h[r + 1] - h[l]) * ipw[l]; // obtiene hash normalizado de s[l..r]
  }

  lli queryVal(int l, int r) {
    Hash hash = query(l, r);
    return (1LL * hash[0] << 32) | hash[1]; // empaqueta los dos hashes en un solo entero
  }
};

int main() {
    string s = "banana";
    Hashing::init();  // Inicializa potencias e inversas
    Hashing hs(s);    // Preprocesa el string
    auto h1 = hs.query(1, 3); // hash("ana")
    auto h2 = hs.query(3, 5); // hash("ana")
    if(h1 == h2) cout << "Las substrings son iguales\n";
}
