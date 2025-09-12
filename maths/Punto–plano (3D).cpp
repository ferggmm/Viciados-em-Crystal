double dist_point_plane(double a,double b,double c,double d,
                        double x0,double y0,double z0){
    return fabs(a*x0+b*y0+c*z0+d)/sqrt(a*a+b*b+c*c);
}

int main(){
    Pt a{0,0}, b{3,4}, p{2,3};

    cout << "dist(a,b) = " << dist_pts(a,b) << "\n";              // 5
    cout << "dist point-line = " << dist_point_line(a,b,p) << "\n"; // 0.6
    cout << "dist point-seg = " << dist_point_segment(a,b,p) << "\n"; // 0.6
    cout << "dist point-circle = " << dist_point_circle({0,0},5,{3,4}) << "\n"; // 0
    cout << "ln(10) = " << log(10) << "\n";
    cout << "atan2(1,1) = " << atan2(1,1) << " rad\n";
}
