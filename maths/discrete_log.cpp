//Statement: resuelve ax≡b(mod m)a^x, con gcd(a,m)=1. Complejidad: O(sqrt m).
long long modpow(long long a,long long e,long long m){
    long long r=1; a%=m;
    while(e){ if(e&1) r=r*a%m; a=a*a%m; e>>=1; }
    return r;
}

long long BSGS(long long a,long long b,long long m){
    a%=m; b%=m;
    long long n=ceil(sqrt(m));
    unordered_map<long long,long long> table;
    long long an=1;
    for(int i=0;i<n;i++) an=an*a%m;
    long long cur=b;
    for(int q=0;q<n;q++){
        table[cur]=q;
        cur=cur*a%m;
    }
    cur=1;
    for(int p=0;p<=n;p++){
        long long val=cur*an%m;
        if(table.count(val)){
            long long ans=p*n - table[val];
            if(ans<m) return (ans+m)%m;
        }
        cur=cur*a%m;
    }
    return -1;
}

cout<<BSGS(3,5,7)<<"\n"; // 3^5 ≡ 5 mod 7 => x=5