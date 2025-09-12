/*Tree de GNU PBDS con order statistics: order_of_key (rank) y find_by_order (k-ésimo).
Complejidad: operaciones O(log⁡n), memoria O(n).
set con order_of_key / find_by_order.
Statement típico:
Insertar, borrar y contestar queries como “¿cuántos elementos < x?” o “¿cuál es el k-ésimo elemento más pequeño?”.
Ejemplo: “Online median”: dado un stream de números, responde la mediana tras cada inserción.*/

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

template<class K, class V = null_type>
using OrderedTree =
    tree<K, V, less<K>, rb_tree_tag, tree_order_statistics_node_update>;
#define rank order_of_key
#define kth find_by_order

OrderedTree<int> os;
os.insert(10); os.insert(5); os.insert(20);
cout << os.rank(10) << "\n";      // # < 10  -> 1
cout << *os.kth(1) << "\n";       // segundo elemento -> 10
