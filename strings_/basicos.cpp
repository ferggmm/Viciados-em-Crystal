int main() {
    // 1. s.substr(l, len) -> substring directo
    string s = "programa";
    cout << s.substr(3, 3) << "\n"; // "gra"
    // 2. s.find(pat, pos) -> encontrar a partir de posicion
    string t = "banana";
    cout << t.find("na") << "\n";   // 2 (primera ocurrencia)
    cout << t.find("na", 3) << "\n"; // 4 (siguiente ocurrencia)
    // 3. reverse(s.begin(), s.end()) -> invertir
    string r = "hola";
    reverse(r.begin(), r.end());
    cout << r << "\n"; // "aloh"
    // 4. rotate(s.begin()+k, s.end(), s.end()) -> rotar
    string q = "abcdef";
    rotate(q.begin(), q.begin()+2, q.end()); // mueve los 2 primeros al final
    cout << q << "\n"; // "cdefab"
    // 5. unique(s.begin(), s.end()) -> eliminar consecutivos iguales
    string u = "aaabbcccaaa";
    auto it = unique(u.begin(), u.end());
    u.resize(it - u.begin());
    cout << u << "\n"; // "abca"
}
