// @Author : GoryK
#include <bits/stdc++.h>
using namespace std;

#define int int64_t

#ifdef LOCAL
  #include "__DEBUG_TOOL.h"
#else 
  #define dbug(...)
#endif

// REGISTER_REFLECT()

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

int rn(int l, int r) {
  return uniform_int_distribution<int>(l, r)(rng);
}

void solve() {  
  int n = 5;
  vector<int> v(n);
  // for (int i = 0; i < n; i ++) {
  //   v[i] = rn(1, 20);
  // }

  v = {4, 0, 2, 0, 2};
  v = {0, 1, 2, 3, 4};

  auto f = [&](int x, int y, int z) -> int {
    if (min({x, y, z}) != 0) return 0;
    if (not (x == 1 or y == 1 or z == 1)) return 1;
    if (not (x == 2 or y == 2 or z == 2)) return 2;
    return 3;
  };

  auto conv = [&]() {
    auto t = v;
    for (int i = 0; i < n; i++) {
      t[i] = f(v[i], v[(i + 1) % n], v[(i + n - 1) % n]);
    }
    v = t;
  };

  dbug(v);

  for (int i = 1; i <= n; i ++) {
    conv();
    cout << "I: " << i << "\n";
    dbug(v);
  }

} 
    
int32_t main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  
  int tt = 1, _ = 0;
  // std::cin >> tt;
  while (tt-- and ++_)
    // std::cout << "TEST CASE : " << _ << endl,
    solve();

  return 0;
} 