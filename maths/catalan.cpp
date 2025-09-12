/*Precomputo de números de Catalan C0,C1,… módulo MOD usando la relación
Ci+1=Ci⋅(4i+2i+2/i+1)​. Se usa en conteos clásicos: parentizaciones, árboles binarios, caminos Dyck, triangulaciones, etc.*/
catalan[0] = 1LL;
fore (i, 0, N) {
  catalan[i + 1] =
      catalan[i] * lli(4 * i + 2) % MOD * fpow(i + 2, MOD - 2) % MOD;
}

const int MOD=1000000007, N=1000000;
long long catalan[N+1];
long long fpow(long long a,long long e){ long long r=1; for(;e;e>>=1){ if(e&1) r=r*a%MOD; a=a*a%MOD; } return r; }
int main(){
  catalan[0]=1;
  for (int i=0;i<N;i++)
    catalan[i+1] = catalan[i]*(4LL*i+2)%MOD*fpow(i+2, MOD-2)%MOD;
  cout<<catalan[1000]<<"\n";
  return 0;
}
