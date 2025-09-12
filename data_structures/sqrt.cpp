const int BLOCK = sqrt(N);
void update(int i) {}

int query(int l, int r) {
  while (l <= r)
    if (l % BLOCK == 0 && l + BLOCK - 1 <= r) {
      // solve for block
      l += BLOCK;
    } else {
      // solve for individual element
      l++;
    }
}

struct SqrtDecomp {
    int n, block;
    vector<long long> arr, bucket;

    SqrtDecomp(const vector<int>& a) {
        n = a.size();
        block = sqrt(n) + 1;   // tamaño de bloque
        arr.assign(a.begin(), a.end());
        bucket.assign(block, 0);
        // precompute sumas por bloque
        for (int i = 0; i < n; i++) bucket[i / block] += arr[i];
    }
    // update puntual: arr[idx] = val
    void update(int idx, int val) {
        int b = idx / block;
        bucket[b] += val - arr[idx];
        arr[idx] = val;
    }
    // query suma en [l,r]
    long long query(int l, int r) {
        long long ans = 0;
        int bl = l / block, br = r / block;

        if (bl == br) { // todo en el mismo bloque
            for (int i = l; i <= r; i++) ans += arr[i];
            return ans;
        }
        // borde izquierdo
        for (int i = l; i < (bl + 1) * block; i++) ans += arr[i];
        // bloques completos
        for (int b = bl + 1; b < br; b++) ans += bucket[b];
        // borde derecho
        for (int i = br * block; i <= r; i++) ans += arr[i];
        return ans;
    }
};

int main() {
    vector<int> a = {1,2,3,4,5,6,7,8,9,10};
    SqrtDecomp sq(a);

    cout << sq.query(0, 4) << "\n";  // 1+2+3+4+5 = 15
    cout << sq.query(3, 8) << "\n";  // 4+5+6+7+8+9 = 39

    sq.update(4, 100); // cambia a[4]=100
    cout << sq.query(0, 4) << "\n";  // 1+2+3+4+100 = 110
    return 0;
}
