/*Dado un polígono convexo, encuentra el par de puntos más lejanos (diámetro del conjunto).
Complejidad: O(n) tras convex hull.
pts[] debe estar en CCW y convexo */
double rotatingCalipers(vector<Pt>& pts){
    int n = pts.size();
    if (n==1) return 0;
    auto dist2=[&](Pt a, Pt b){
        double dx=a.x-b.x, dy=a.y-b.y;
        return dx*dx+dy*dy;
    };
    int j=1; double ans=0;
    for(int i=0;i<n;i++){
        int ni=(i+1)%n;
        while (fabs(cross(pts[ni]-pts[i], pts[(j+1)%n]-pts[i])) >
               fabs(cross(pts[ni]-pts[i], pts[j]-pts[i])))
            j=(j+1)%n;
        ans=max({ans, dist2(pts[i],pts[j]), dist2(pts[ni],pts[j])});
    }
    return sqrt(ans);
}

vector<Pt> hull={{0,0},{4,0},{4,3},{0,3}};
cout << rotatingCalipers(hull) << "\n"; // 5 (distancia entre (0,0) y (4,3))