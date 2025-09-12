/*Teorema de Lucas para computar (n/k) mod MOD (primo) cuando n,k pueden ser muy grandes: descompone en base MOD y usa choose(n%MOD, k%MOD) en subproblemas chicos. Útil en combinatoria modular de rangos grandes.*/
lli lucas(lli n, lli k) {
  if (k == 0)
    return 1LL;
  return lucas(n / MOD, k / MOD) * choose(n % MOD, k % MOD) % MOD;
}

const int MOD = 1000003; // primo para Lucas
// --- Tu precompute clásico ----
const int N = MOD; // basta hasta MOD-1
long long fac[N], ifac[N];
long long fpow(long long a,long long e){ long long r=1; for(;e;e>>=1){ if(e&1) r=r*a%MOD; a=a*a%MOD; } return r; }
long long choose_small(int n,int k){ if(n<0||k<0||n<k) return 0; return fac[n]*ifac[k]%MOD*ifac[n-k]%MOD; }
// --- Tu Lucas tal cual ---
long long lucas(long long n,long long k){
  if(k==0) return 1LL;
  return lucas(n/MOD, k/MOD) * choose_small(n%MOD, k%MOD) % MOD;
}

int main(){
  fac[0]=1; for(int i=1;i<N;i++) fac[i]=fac[i-1]*i%MOD;
  ifac[N-1]=fpow(fac[N-1], MOD-2);
  for(int i=N-2;i>=0;i--) ifac[i]=1LL*(i+1)*ifac[i+1]%MOD;
  cout << lucas(1000000000000LL, 1234567LL) << "\n";
  return 0;
}
