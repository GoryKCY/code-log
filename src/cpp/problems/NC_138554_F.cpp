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
  vector<int> a(n + 1);
  for (int i = 1; i <= n; i++) {
    cin >> a[i];
  }

  vector<vector<int>> g(n + 1);
  for (int i = 1; i < n; i++) {
    int u, v; cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  } 

  vector<double> mx(n + 1, 0);
  for (int i = 1; i <= n; i++) {
    
  }
  auto cnt = vector<int>(n + 1, 0);
  auto dfs = [&](auto&& sef, int u, int f) -> void {
    if ((int)g[u].size() == 1 and u != 1) {
      mx[u] = 0; 
    } else {
      for (int& v : g[u]) if (v != f) {
        sef(sef, v, u);
        if (mx[u] < )
        mx[u] = max()
      }
    }
  };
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