template<class T, class F>
pair<T,T> ternary(T lo, T hi, F f) {
  fore(it, 0, 234) {                 // iteraciones fijas
    T m1 = lo + (hi - lo) / 3.0;
    T m2 = hi - (hi - lo) / 3.0;
    (f(m1) <= f(m2) ? hi : lo) = (f(m1) <= f(m2) ? m2 : m1);
  }
  return min({ make_pair(f(lo), lo), make_pair(f((lo+hi)/2), (lo+hi)/2), make_pair(f(hi), hi) });
}

auto f = [&](long double x){ return (x-3)*(x-3)+1; };
auto [val, arg] = ternary<ld>(-100, 100, f);
