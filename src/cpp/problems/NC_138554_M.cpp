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

void solve() {  
  int n; cin >> n;
  using pii = pair<int, int>;
  auto a = vector<pii>(1, pair(0, 0));
  for (int i = 1; i <= n; i ++) {
    int x, w; cin >> x >> w;
    w += a.back().first;
    a.push_back(pair(w, x));
  }

  int t; cin >> t;
  while (t --) {
    int x; cin >> x;
    cout << lower_bound(a.begin(), a.end(), pair(x, INT_MAX)) -> second << "\n";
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