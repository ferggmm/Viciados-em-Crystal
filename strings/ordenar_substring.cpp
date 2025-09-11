/*Compara dos substrings por orden lexicografico usando LCP + SA.
Devuelve true si s[l1..r1] < s[l2..r2].*/
bool substring_less(const SuffixArray<string>& SA, int l1, int r1, int l2, int r2) {
    return SA.compare({l1, r1}, {l2, r2});
}
