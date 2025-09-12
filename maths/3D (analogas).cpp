/*3D (análogas)*/
struct P3{ long long x,y,z; };
long long manhattan3(P3 a,P3 b){
    return llabs(a.x-b.x)+llabs(a.y-b.y)+llabs(a.z-b.z);
}
double euclid3(P3 a,P3 b){
    return sqrt((a.x-b.x)*(a.x-b.x) + (a.y-b.y)*(a.y-b.y) + (a.z-b.z)*(a.z-b.z));
}
long long chebyshev3(P3 a,P3 b){
    return max({llabs(a.x-b.x), llabs(a.y-b.y), llabs(a.z-b.z)});
}
