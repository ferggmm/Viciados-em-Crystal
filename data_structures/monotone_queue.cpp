/*Mantiene una cola monótona para sliding window min/max en O(1)O(1)O(1) amortizado.
Muy usada en DP y problemas de ventanas deslizantes.
MonotoneQueue<int, greater<int>> = Max-MonotoneQueue*/
template<class T, class F = less<T>>
struct MonotoneQueue {
  deque<pair<T, int>> q;
  F f;

  void add(int pos, T val) {
    while (q.size() && !f(q.back().f, val)) q.pop_back();
    q.emplace_back(val, pos);
  }

  void trim(int pos) { // >= pos
    while (q.size() && q.front().s < pos) q.pop_front();
  }

  T query() {
    return q.empty() ? T() : q.front().f;
  }
};

int main() {
  MonotoneQueue<int, greater<int>> mq; // max en ventana
  mq.add(0,5); mq.add(1,3); mq.add(2,7);
  mq.trim(1); // descarta <1
  cout<<mq.query()<<"\n"; // 7
}

