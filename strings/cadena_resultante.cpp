/*Devuelve la cadena rotada minima (no solo el indice).*/
template<class T>
T minRotationString(const T& s) {
    int n = (int)s.size();
    if(n == 0) return s;
    int idx = minRotation(s);
    T t = s;
    T out; out.reserve(n);
    for(int k = 0; k < n; ++k) out.push_back(t[(idx + k) % n]);
    return out;
}
