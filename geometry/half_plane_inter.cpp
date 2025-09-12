/*Statement: dado un conjunto de semi-planos (rectas dirigidas), encuentra la intersección convexa (polígono resultante).
Complejidad: O(nlog⁡n).*/
struct Halfplane {
    Pt p, pq; double ang;
    Halfplane() {}
    Halfplane(Pt a, Pt b): p(a), pq(b-a){
        ang = atan2(pq.y,pq.x);
    }
    bool out(Pt r){ return cross(pq,r-p)<0; }
};

bool halfCmp(const Halfplane& a, const Halfplane& b){
    if (fabs(a.ang-b.ang)<1e-9) return cross(a.pq,b.p-a.p)<0;
    return a.ang<b.ang;
}

vector<Pt> halfplaneIntersection(vector<Halfplane>& H){
    sort(H.begin(),H.end(),halfCmp);
    deque<Halfplane> dq; deque<Pt> pts;
    for(auto& h:H){
        while(pts.size() && h.out(pts.back())){ dq.pop_back(); pts.pop_back(); }
        while(pts.size() && h.out(pts.front())){ dq.pop_front(); pts.pop_front(); }
        if(dq.size()){
            // intersección de h y dq.back()
            double a1=h.pq.y, b1=-h.pq.x, c1=a1*h.p.x+b1*h.p.y;
            double a2=dq.back().pq.y, b2=-dq.back().pq.x, c2=a2*dq.back().p.x+b2*dq.back().p.y;
            double det=a1*b2-a2*b1;
            pts.push_back({(b2*c1-b1*c2)/det,(a1*c2-a2*c1)/det});
        }
        dq.push_back(h);
    }
    // cerrar polígono
    vector<Pt> poly(pts.begin(),pts.end());
    return poly;
}

vector<Halfplane> H;
H.push_back(Halfplane({0,0},{1,0})); // x>=0
H.push_back(Halfplane({0,0},{0,1})); // y>=0
H.push_back(Halfplane({10,0},{10,10})); // x<=10
H.push_back(Halfplane({0,10},{10,10})); // y<=10
auto poly=halfplaneIntersection(H);
cout<<poly.size()<<"\n"; // debe ser 4 (el cuadrado)
