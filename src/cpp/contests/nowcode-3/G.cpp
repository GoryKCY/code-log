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
  int n, m;
  cin >> n >> m;
  vector<vector<int>> g(n + 1, vector<int>(m + 1));
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
      cin >> g[i][j];
    }
  }

  unordered_map<int, map<int, int>> mn, mx;
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
      int v = g[i][j];
      if (mn[v].find(i) == mn[v].end()) {
        mn[v][i] = mx[v][i] = j;
      } else {
        mn[v][i] = min(mn[v][i], j);
        mx[v][i] = max(mx[v][i], j);
      }
    }
  }

  vector<vector<int>> diff(n + 2, vector<int>(m + 2));

  for (auto& [v, _] : mn) {
    vector<int> rows;
    for (auto& [r, _c] : mn[v]) rows.push_back(r);
    int k = rows.size();
    if (k < 2) continue; 

    vector<int> pref_min(k), suff_max(k);
    for (int i = 0; i < k; i++) {
      pref_min[i] = mn[v][rows[i]];
      if (i) pref_min[i] = min(pref_min[i], pref_min[i - 1]);
    }
    for (int i = k - 1; i >= 0; i--) {
      suff_max[i] = mx[v][rows[i]];
      if (i < k - 1) suff_max[i] = max(suff_max[i], suff_max[i + 1]);
    }

    for (int t = 0; t < k - 1; t++) {
      int L = pref_min[t];   
      int R = suff_max[t + 1]; 
      if (L >= R) continue;   
      int r1 = rows[t], r2 = rows[t + 1];
      diff[r1][L]     += 1;
      diff[r1][R + 1] -= 1;
      diff[r2 + 1][L] -= 1;
      diff[r2 + 1][R + 1] += 1;
    }
  }

  vector<vector<int>> ans(n + 2, vector<int>(m + 2));
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
      ans[i][j] = ans[i - 1][j] + ans[i][j - 1] - ans[i - 1][j - 1] + diff[i][j];
      cout << (ans[i][j] > 0);
    }
    cout << "\n";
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