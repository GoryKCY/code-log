// @Author : GoryK
#include <bits/stdc++.h>
using namespace std;

#define int int64_t

#define INT_MAX (LLONG_MAX / 2)

#ifdef LOCAL
  #include "__DEBUG_TOOL.h"
#else 
  #define dbug(...)
#endif

// REGISTER_REFLECT()

void solve() {  
  int n, m, k;
  cin >> n >> m >> k;
  vector<vector<int>> g(n + 1);
  for (int i = 1; i <= m; i++) {
    int u, v; cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  }

  vector<vector<int>> dis(n + 1, {INT_MAX, INT_MAX}), 
                      vis(n + 1, {0, 0});
  using pii = pair<int, int>;
  priority_queue<pii, vector<pii>, greater<pii>> pq;
  pq.push({0, 1}); 
  // vis[1][0] = 1; dis[1][0] = 0;
  while (!pq.empty()) {
    auto [w, u] = pq.top(); pq.pop();
    if (w > dis[u][w & 1] or vis[u][w & 1]) continue;
    //  or vis[u][w & 1]
    dis[u][w & 1] = w; vis[u][w & 1] = 1;
    for (int& v : g[u]) {
      int nw = w + 1;
      if (vis[v][nw & 1] == 0) {
        pq.push(pii(nw, v));
      }
    }
  }
  
  // dbug(dis);

  vector<int> ans(n + 1, INT_MAX); ans[1] = 0;
  for (int i = 2; i <= n; i++) {
    if (dis[i][0] != INT_MAX) {
      if (dis[i][0] % k == 0) {
        ans[i] = dis[i][0];
      }
      int t1 = dis[i][0] + (k - dis[i][0] % k), t2 = t1 + k;
      if ((t1 - dis[i][0]) % 2 == 0) {
        ans[i] = min(ans[i], t1);
      } else if ((t2 - dis[i][0]) % 2 == 0) {
        ans[i] = min(ans[i], t2);
      }
    } 
    
    if (dis[i][1] != INT_MAX) {
      if (dis[i][1] % k == 0) {
        ans[i] = min(ans[i], dis[i][1]);
      }
      int t1 = dis[i][1] + (k - dis[i][1] % k), t2 = t1 + k;
      if ((t1 - dis[i][1]) % 2 == 0) {
        ans[i] = min(ans[i], t1);
      } else if ((t2 - dis[i][1]) % 2 == 0) {
        ans[i] = min(ans[i], t2);
      }
    }
  } 

  for (int i = 1; i <= n; i ++) {
    cout << (ans[i] == INT_MAX ? -1 : ans[i]) << " \n"[i == n];
  }
} 
  
/*
dis = [[2147483647, 2147483647], 
[0, 5], [4, 1], [2, 3], [2, 3]]

dis = [[2147483647, 2147483647], 
[0, 2147483647], 
[2147483647, 1], 
[2, 2147483647], 
[2147483647, 3], 
[4, 2147483647]]
0 2 4 4 6
if ((k * 1000000 - dis[i][0]) % 2 == 0) {
  ans[i] = min(ans[i], dis[i][0] + (k - dis[i][0] % k));
}

if ((k * 1000000 - dis[i][1]) % 2 == 0) {
  ans[i] = min(ans[i], dis[i][1] + (k - dis[i][1] % k));
}

*/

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