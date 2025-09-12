struct Pt { double x,y; };
double dot(Pt a, Pt b){ return a.x*b.x + a.y*b.y; }  // producto escalar
double cross(Pt a, Pt b){ return a.x*b.y - a.y*b.x; } // producto cruz 2D
double norm(Pt a){ return hypot(a.x,a.y); }           // magnitud

Pt u{3,4}, v{1,0};
cout << dot(u,v) << "\n";   // 3
cout << cross(u,v) << "\n"; // -4
cout << norm(u) << "\n";    // 5
