lli lcm(lli a,lli b){
  lli gd=gcd(a,b);
  a/=gd;
   a*=b;
  return a;
}