/*Dos variantes de n/k: Modular con fac/ifac (rápida para muchas queries). Entera sin módulo (producto/ división) para n moderado.*/
lli choose(int n, int k) {
  if (n < 0 || k < 0 || n < k)
    return 0LL;
  return fac[n] * ifac[k] % MOD * ifac[n - k] % MOD;
}

lli choose(int n, int k) {
  lli r = 1;
  int to = min(k, n - k);
  if (to < 0)
    return 0;
  fore (i, 0, to)
    r = r * (n - i) / (i + 1);
  return r;
}

const int MOD=1000000007, N=1000000;
long long fac[N+1], ifac[N+1];
long long fpow(long long a,long long e){ long long r=1; for(;e;e>>=1){ if(e&1) r=r*a%MOD; a=a*a%MOD; } return r; }
long long choose_mod(int n,int k){ if(n<0||k<0||n<k) return 0;
  return fac[n]*ifac[k]%MOD*ifac[n-k]%MOD; }

int main(){
  fac[0]=1; for(int i=1;i<=N;i++) fac[i]=1LL*i*fac[i-1]%MOD;
  ifac[N]=fpow(fac[N],MOD-2); for(int i=N;i>0;i--) ifac[i-1]=1LL*i*ifac[i]%MOD;
  cout<<choose_mod(10,3)<<"\n";     // 120
  // versión entera rápida sin módulo:
  auto choose_int=[&](int n,int k){ long long r=1; k=min(k,n-k);
    for(int i=0;i<k;i++) r=r*(n-i)/(i+1); return r; };
  cout<<choose_int(10,3)<<"\n";     // 120
  return 0;
}
