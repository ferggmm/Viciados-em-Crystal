/*Constantes (<numbers>, C++20+)
*/
#include <numbers>
double pi   = numbers::pi;   // 3.14159...
double e    = numbers::e;    // 2.71828...
double phi  = numbers::phi;  // 1.61803...
/*Derivadas numéricas (aprox.)*/
double f(double x){ return sin(x)+x*x; }
double deriv(double x){
    double h = 1e-8;
    return (f(x+h)-f(x-h))/(2*h);
}

int main(){
    cout << deriv(1.0) << "\n"; // ≈ cos(1)+2*1
}
