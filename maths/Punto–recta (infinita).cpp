double dist_point_line(Pt a, Pt b, Pt p){
    return fabs(cross({b.x-a.x,b.y-a.y},{p.x-a.x,p.y-a.y})) / dist_pts(a,b);
}
