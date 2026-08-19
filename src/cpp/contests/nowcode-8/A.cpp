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
  int n, m; cin >> n >> m;
  vector<vector<char>> G(n + 1, vector<char>(m + 1));
  for (int i = 1; i <= n; i ++) {
    for (int j = 1; j <= m; j++) {
      char c; cin >> c;
      G[i][j] = c;
    }
  }

  using pii = pair<int, int>;
  vector<pii> ans;
} 
    
int32_t main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  
  int tt = 1, _ = 0;
  std::cin >> tt;
  while (tt-- and ++_)
    // std::cout << "TEST CASE : " << _ << endl,
    solve();

  return 0;
} 