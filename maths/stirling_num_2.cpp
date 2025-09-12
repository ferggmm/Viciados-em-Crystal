/* Calcula S(n,k), Números de Stirling de 2ª especie (particiones de un conjunto de tamaño nnn en kkk bloques no vacíos) usando la fórmula por inclusión–exclusión
Útil para conteos de particiones, Bell, DP de clases de equivalencia, etc.
Complejidad: O(k) por llamada (asumiendo choose, potencias y ifac(k) disponibles).*/
Mint stirling2(int n, int k) {
  Mint sum = 0;
  fore (i, 0, k + 1)
    sum += fpow<Mint>(-1, i) * choose(k, i) * fpow<Mint>(k - i, n);
  return sum * ifac(k);
};

const int MOD = 1000000007;
// Mint mínimo (sólo lo básico que usa tu función)
struct Mint {
  int v; Mint(long long x=0){ v=int((x%MOD+MOD)%MOD); }
  Mint operator+(Mint o)const{return Mint(v+o.v);}
  Mint operator*(Mint o)const{return Mint(1LL*v*o.v%MOD);}
  Mint operator-(Mint o)const{return Mint(v-o.v);}
  Mint inv() const { long long a=v,e=MOD-2,r=1; for(;e;e>>=1){ if(e&1) r=r*a%MOD; a=a*a%MOD; } return Mint(r); }
};
Mint operator*(long long k, Mint a){ return Mint(k)*a; }
// precompute factoriales para choose-ifac
const int MAXK = 100000;
Mint fac_[MAXK+1], ifac_[MAXK+1];
Mint fpow(Mint a, long long e){ Mint r=1; for(;e;e>>=1){ if(e&1) r=r*a; a=a*a; } return r; }
Mint choose(int n,int k){ if(n<0||k<0||n<k) return 0; return fac_[n]*ifac_[k]*ifac_[n-k]; }
Mint ifac(int k){ return ifac_[k]; }
// --- tu función tal cual ---
Mint stirling2(int n, int k) {
  Mint sum = 0;
  for (int i = 0; i <= k; ++i)
    sum = sum + fpow(Mint(-1), i) * choose(k, i) * fpow(Mint(k - i), n);
  return sum * ifac(k);
}

int main() {
  // inicializa hasta el k que vayas a consultar
  fac_[0]=1; for(int i=1;i<=MAXK;i++) fac_[i]=fac_[i-1]*Mint(i);
  ifac_[MAXK]=fac_[MAXK].inv(); for(int i=MAXK;i>0;i--) ifac_[i-1]=ifac_[i]*Mint(i);

  int n=5,k=2;
  cout << stirling2(n,k).v << "\n"; // S(5,2)=15
  return 0;
}
