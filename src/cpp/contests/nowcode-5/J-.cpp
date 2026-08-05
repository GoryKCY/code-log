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
  int n, k; cin >> n >> k;
  vector<int> v(n);
  for (int i = 0; i < n; i++) {
    cin >> v[i];
  }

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

  map<vector<int>, int> mp;
  map<int, vector<int>> ans;
  int end = 0, sta = 0; 
  mp[v] = 0; ans[0] = v;
  for (int i = 1; i <= 100; i ++) {
    conv();
    if (mp.count(v)) { sta = mp[v]; break; }
    mp[v] = ++end;
    ans[end] = v;
  }

  int period =  end - sta + 1;
  int base = sta - 1;
  if (k <= base) {
    for (auto& x : ans[k]) {
      cout << x << " ";
    }
    dbug(1);
  } else {
    k -= base + 1;
    for (auto& x : ans[sta + k % period]) {
      cout << x << " "; 
    }
  }
} 
    
int32_t main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  
  int tt = 1, _ = 0;
//   std::cin >> tt;
  int ans = 0;
  while (tt-- and ++_)
    // std::cout << "TEST CASE : " << _ << endl,
    // ans = max(ans, solve());
    solve();

  // cout << ans << "\n";

  return 0;
} 