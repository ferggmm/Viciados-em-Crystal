struct Pt{ long long x,y; };
long long manhattan(Pt a, Pt b){
    return llabs(a.x - b.x) + llabs(a.y - b.y);
}
