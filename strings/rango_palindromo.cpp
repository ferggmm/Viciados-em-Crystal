//Query en O(1): es palíndromo [l,r]?
bool is_palindrome(const string& s, const vector<vector<int>>& pal, int l, int r) {
    int len = r - l + 1;
    int mid = (l + r) / 2;
    if(len % 2 == 1) // Palindromo impar centrado en mid
        return pal[1][mid] >= (len + 1) / 2;
    else // Palindromo par centrado entre mid y mid+1
        return pal[0][mid + 1] >= len / 2;
}
