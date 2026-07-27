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
  int C, K, G;
  cin >> C >> K >> G;
  int q; cin >> q;
  vector<vector<vector<int>>> a(C + 1, vector<vector<int>>(K + 1, vector<int>(G + 1, 1)));
  while (q --) {
    int x1, y1, z1; cin >> x1 >> y1 >> z1;
    int x2, y2, z2; cin >> x2 >> y2 >> z2;
    for (int i = x1; i <= x2; i++) {
      for (int j = y1; j <= y2; j++) {
        for (int k = z1; k <= z2; k++) {
          a[i][j][k] = 0;
        }
      }
    }
  }

  int ans = 0;
  for (int i = 1; i <= C; i ++) {
    for (int j = 1; j <= K; j++) {
      for (int k = 1; k <= G; k++) {
        ans += a[i][j][k];
      }
    }
  }

  cout << ans << "\n"; 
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