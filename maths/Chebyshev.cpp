/*𝐿∞ – Chebyshev (rey de ajedrez)*/

long long chebyshev(Pt a, Pt b){
    return max(llabs(a.x - b.x), llabs(a.y - b.y));
}

Pt p{0,0}, q{3,4};
cout << manhattan(p,q)  << "\n"; // 7
cout << euclid(p,q)     << "\n"; // 5.0
cout << chebyshev(p,q)  << "\n"; // 4
