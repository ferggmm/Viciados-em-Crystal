/*Precomputo de fac[] e ifac[] hasta N para combinatoria modular rápida (muchas queries).
Complejidad: O(N)tiempo y memoria.*/
fac[0] = 1LL;
fore (i, 1, N)
  fac[i] = lli(i) * fac[i - 1] % MOD;
ifac[N - 1] = fpow(fac[N - 1], MOD - 2, MOD);
for (int i = N - 2; i >= 0; i--) ifac[i] = lli(i + 1) * ifac[i + 1] % MOD;

const int MOD=1000000007, N=1000000;
long long fac[N], ifac[N];
long long fpow(long long a,long long e){ long long r=1; for(;e;e>>=1){ if(e&1) r=r*a%MOD; a=a*a%MOD; } return r; }
int main(){
  fac[0]=1; for(int i=1;i<N;i++) fac[i]=1LL*i*fac[i-1]%MOD;
  ifac[N-1]=fpow(fac[N-1], MOD-2);
  for(int i=N-2;i>=0;i--) ifac[i]=1LL*(i+1)*ifac[i+1]%MOD;
  // Ejemplo: C(10,3)
  auto choose=[&](int n,int k){ if(n<0||k<0||n<k) return 0LL;
    return fac[n]*ifac[k]%MOD*ifac[n-k]%MOD; };
  cout << choose(10,3) << "\n"; // 120
  return 0;
}
