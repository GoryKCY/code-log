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

int solve() {  
  int n = 5;
  vector<int> v(n);
  // for (int i = 0; i < n; i ++) {
  //   v[i] = rn(1, 20);
  // }

  v = {1, 0, 1, 0, 1};

  // v = {4, 0, 2, 0, 2};
  // v = {0, 1, 2, 3, 4};

  auto f = [&](int x, int y, int z) -> int {
    return x + y + z - min({x, y, z}) - max({x, y, z});
  };

  auto conv = [&]() {
    auto t = v;
    for (int i = 0; i < n; i++) {
      t[i] = f(v[i], v[(i + 1) % n], v[(i + n - 1) % n]);
    }
    v = t;
  };

  // cout << "orin: "; dbug(v);

  map<vector<int>, int> mp;

  int d = 0; mp[v] = 1;
  for (int i = 1; i <= 100; i ++) {
    conv();
    if (mp[v]){
      // dbug(d);
      break;
    } else {
      d++;
    }
    // cout << "I: " << i << "\n";
    // dbug(v);
    mp[v] = 1;
  }

  return d;
} 
    
int32_t main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  
  int tt = 1, _ = 0;
  std::cin >> tt;
  int ans = 0;
  while (tt-- and ++_)
    // std::cout << "TEST CASE : " << _ << endl,
    ans = max(ans, solve());

  cout << ans << "\n";

  return 0;
} 