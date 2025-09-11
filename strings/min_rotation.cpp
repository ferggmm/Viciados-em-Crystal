/*Minimum Lexicographic Rotation (Booth, O(n))
Encontrar la rotacion ciclica de una cadena que sea la mas pequena en orden lexicografico
Requisitos:
- T debe soportar size() y acceso aleatorio: s[i].
- s no vacio. Si s esta vacio, devuelve 0.*/
template<class T>
int minRotation(const T& s) {
    int n = (int)s.size();
    if(n == 0) return 0;
    int i = 0, j = 1;
    while(i < n && j < n) {
        int k = 0;
        while(k < n && s[(i + k) % n] == s[(j + k) % n]) ++k;
        if(k == n) break; // todas las rotaciones son iguales
        if(s[(i + k) % n] <= s[(j + k) % n]) {
            j += k + 1;
        } else {
            i += k + 1;
        }
        if(i == j) ++j;
    }
    return (i < n) ? i : j;
}

int main() {
    string s = "bbaaccaadd";
    int idx = minRotation(s);
    cout << "idx = " << idx << "\n";                     // indice de inicio
    cout << "rot = " << minRotationString(s) << "\n";    // rotacion minima
    return 0;
}
/*Las rotaciones posibles son (mover el prefijo al final):
"bbaaccaadd"
"baaccaaddb"
"aaccaaddbb" 
"accaaddbba"
"ccaaddbbaa"
"caaddbbaac"
"aaddbbaacc"
"addbbaacca"
"ddbbaaccaa"
"dbbaaccaadd"
La minima lexicograficamente es "aaccaaddbb" (rotacion 3).
El algoritmo minRotation(s) te devuelve el indice donde empieza esa rotacion (en este caso 2 porque empieza en el
tercer caracter 'a').*/