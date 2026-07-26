// @Author : GoryK
#pragma GCC optimize("Ofast, unroll-loops")
#pragma GCCtarget("avx2")
#include <bits/stdc++.h>
using namespace std;

#define int int64_t

#ifdef LOCAL
#include "__DEBUG_TOOL.h"
#else
#define dbug(...)
#endif

int n, m;
// REGISTER_REFLECT()
struct point {
  int x, y;
  bool operator<(const point& a) const {
    if (x == a.x) return y < a.y;
    return x < a.x;
  }
};

vector<vector<int>> ans;

void solve() {
  cin >> n >> m;

  ans.assign(n + 1, vector<int>(m + 1, 0));
  vector<vector<int>> grid(n + 1, vector<int>(m + 1));
  unordered_map<int, vector<point>> mp;
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
      cin >> grid[i][j];
      mp[grid[i][j]].push_back({i, j});
    }
  }
  
  for (auto& [v, arr] : mp) {
    sort(arr.begin(), arr.end());
    int k = (int)arr.size();
    for (int i = 0; i < k; i++) {
      for (int j = 0; j < k; j++) {
        if (arr[j].x > arr[i].x and arr[j].y > arr[i].y){
          for(int a=arr[i].x;a<=arr[j].x;a++){
            for(int b=arr[i].y;b<=arr[j].y;b++){
              ans[a][b]=1;
            }
          }
        }
      }
    }
  }
  
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
      cout << ans[i][j];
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