double dist_point_segment(Pt a, Pt b, Pt p){
    double vx=b.x-a.x, vy=b.y-a.y;
    double t=((p.x-a.x)*vx+(p.y-a.y)*vy)/(vx*vx+vy*vy);
    t=max(0.0,min(1.0,t));
    Pt proj{a.x+t*vx,a.y+t*vy};
    return dist_pts(p,proj);
}
