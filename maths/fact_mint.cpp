/*fac(i), ifac(i), choose(n,k) perezosos usando un tipo modular Mint (con inv() definido). Ideal si vas creciendo el límite sobre la marcha.
Complejidad: amortizada O(1) por llamada (cada índice se calcula una vez). Memoria O(U) con U = máx. índice solicitado.*/
Mint fac(int i) {
  static vector<Mint> dp(1, 1);
  while (dp.size() <= i) dp.pb(dp.back() * sz(dp));
  return dp[i];
}

Mint ifac(int i) {
  static vector<Mint> dp;
  while (dp.size() <= i) dp.emplace_back(fac(dp.size()).inv());
  return dp[i];
}

Mint choose(int n, int k) {
  if (n < 0 || k < 0 || n < k)
    return 0;
  return fac(n) * ifac(k) * ifac(n - k);
}

const int MOD=1000000007;
struct Mint{ int v; Mint(long long x=0){ v=int((x%MOD+MOD)%MOD);}
  Mint operator*(Mint o)const{return 1LL*v*o.v%MOD;}
  Mint operator+(Mint o)const{return (v+o.v)%MOD;}
  Mint inv() const { // MOD primo
    long long a=v,e=MOD-2,r=1; for(;e;e>>=1){ if(e&1) r=r*a%MOD; a=a*a%MOD; } return Mint(r);
  }
};

Mint fac(int i); Mint ifac(int i); Mint choose(int n,int k); // declara (pega arriba tus funcs)
int main(){
  // Pega aquí las 3 funciones de tu archivo.
  cout << choose(10,3).v << "\n"; // 120
  return 0;
}
