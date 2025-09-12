double euclid(Pt a, Pt b){
    return hypot(double(a.x - b.x), double(a.y - b.y));
}
// versión sin sqrt (para comparar distancias):
long long euclid2_sq(Pt a, Pt b){
    long long dx=a.x-b.x, dy=a.y-b.y;
    return dx*dx + dy*dy;
}
