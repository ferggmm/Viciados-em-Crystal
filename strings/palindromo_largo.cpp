pair<int,string> longest_palindrome(const string& s) {
    auto pal = manacher(s);
    int n = s.size();
    int best_len = 0, best_l = 0;
    // Impares
    for(int i = 0; i < n; i++) {
        int len = 2 * pal[1][i] - 1;
        if(len > best_len) {
            best_len = len;
            best_l = i - pal[1][i] + 1;
        }
    }
    // Pares
    for(int i = 0; i < n; i++) {
        int len = 2 * pal[0][i];
        if(len > best_len) {
            best_len = len;
            best_l = i - pal[0][i];
        }
    }
    return {best_len, s.substr(best_l, best_len)};
}
