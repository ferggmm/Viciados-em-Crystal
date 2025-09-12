/*Computa la orden de Hilbert para (x,y) y un pw (potencia de 2). Usado para ordenar queries (tipo Mo 2D) y reducir “saltos de cache”.
Complejidad: O(log⁡ coord) por punto
Dadas Q queries en subarreglos [l,r] de un arreglo, ordena las queries para minimizar movimientos (Mo’s algorithm).
Ejemplo: “Contar frecuencias de valores distintos en queries de rango”.*/
lli hilbert(int x, int y, int pw = 21, int rot = 0) {
  if (pw == 0) return 0;
  int hpw = 1 << (pw - 1);
  int k = ((x < hpw ? y < hpw ? 0 : 3 : y < hpw ? 1 : 2) + rot) & 3;
  const int d[4] = {3, 0, 0, 1};
  lli a = 1LL << ((pw << 1) - 2);
  lli b = hilbert(x & (x ^ hpw), y & (y ^ hpw), pw - 1, (rot + d[k]) & 3);
  return k * a + (d[k] ? a - b - 1 : b);
}

vector<pair<int,int>> pts={{1,2},{100,3},{7,9}};
sort(pts.begin(), pts.end(), [&](auto A, auto B){
  return hilbert(A.first, A.second) < hilbert(B.first, B.second);
});
