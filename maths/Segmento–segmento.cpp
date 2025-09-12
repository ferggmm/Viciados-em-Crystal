double dist_segment_segment(Pt a, Pt b, Pt c, Pt d){
    return min({ dist_point_segment(a,b,c),
                 dist_point_segment(a,b,d),
                 dist_point_segment(c,d,a),
                 dist_point_segment(c,d,b) });
}
