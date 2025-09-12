/*Macros y utilidades para comparar long double con tolerancia EPS, constantes útiles y sgn. Esto evita errores por flotantes en igualdad/orden.
/*
Constantes y comparadores con tolerancia EPS.
Usa long double (ld).*/
const ld EPS = 1e-20L;
const ld INF = 1e18L;
const ld PI  = acosl(-1.0L);
enum { ON = -1, OUT, IN, OVERLAP };
#define eq(a,b)  (fabsl((a)-(b)) <= +EPS)
#define neq(a,b) (!eq(a,b))
#define geq(a,b) ((a)-(b) >= -EPS)
#define leq(a,b) ((a)-(b) <= +EPS)
#define ge(a,b)  ((a)-(b) >  +EPS)
#define le(a,b)  ((a)-(b) <  -EPS)
int sgn(ld a) { return (a > EPS) - (a < -EPS); }

ld a = 0.3L, b = 0.1L*3;
if (eq(a,b)) { /* iguales con EPS */ }
if (geq(a,b)) { /* a >= b con tolerancia */ }