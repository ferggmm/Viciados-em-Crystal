/*Cir hereda de Pt y trae helpers: contains, tangency(p) (tangentes desde un punto), intersección con círculo y línea, y circunferencia por 3 puntos. Perfecto para problemas de tangencia (como tu imagen), cortes y construcción de circunferencias.
/*Definición y utilidades de círculo */
struct Cir : Pt {
  ld r;
  Cir() {}
  Cir(ld x, ld y, ld r): Pt(x,y), r(r) {}
  Cir(Pt p, ld r): Pt(p), r(r) {}

  int contains(Pt p) {
    ld l = (p - *this).length() - r;     // IN / ON / OUT con EPS
    return le(l,0) ? IN : eq(l,0) ? ON : OUT;
  }

  Pt projection(Pt p) {                  // foot del radio hacia p
    return *this + (p - *this).unit() * r;
  }

  vector<Pt> tangency(Pt p) {            // tangentes desde p (externo)
    Pt v = (p - *this).unit() * r;
    ld d2 = (p - *this).norm(), d = sqrt(d2);
    if (leq(d,0)) return {};
    Pt v1 = v * (r / d);
    Pt v2 = v.perp() * (sqrt(d2 - r*r) / d);
    return {*this + v1 - v2, *this + v1 + v2};
  }

  vector<Pt> intersection(Cir c) {       // círculo–círculo
    ld d = (c - *this).length();
    if (eq(d,0) || ge(d, r + c.r) || le(d, abs(r - c.r))) return {};
    Pt v = (c - *this).unit();
    ld a = (r*r + d*d - c.r*c.r) / (2*d);
    Pt p = *this + v * a;
    if (eq(d, r + c.r) || eq(d, abs(r - c.r))) return {p};
    ld h = sqrt(r*r - a*a);
    Pt q = v.perp() * h;
    return {p - q, p + q};
  }

  template<class Line>
  vector<Pt> intersection(Line l) {      // círculo–línea
    ld h2 = r*r - l.v.cross(*this - l.a) * l.v.cross(*this - l.a) / l.v.norm();
    Pt p = l.a + l.v * l.v.dot(*this - l.a) / l.v.norm();
    if (eq(h2,0)) return {p};
    if (le(h2,0)) return {};
    Pt q = l.v.unit() * sqrt(h2);
    return {p - q, p + q};
  }

  Cir(Pt a, Pt b, Pt c) {                // por tres puntos
    Pt mab=(a+b)/2, mcb=(b+c)/2;
    Seg ab(mab, mab + (b - a).perp());
    Seg cb(mcb, mcb + (b - c).perp());
    Pt o = ab.intersection(cb);
    *this = Cir(o, (o - a).length());
  }
};
//Uso minimo (tangentes desde un punto exterior):
Cir C({0,0}, 3);
Pt P2{6,0};
auto T = C.tangency(P2);   // dos puntos de tangencia a y b
// T[0], T[1] son los puntos como en tu figura
