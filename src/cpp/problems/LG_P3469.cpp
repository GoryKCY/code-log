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

// ==================== 匈牙利算法 — 二分图最大匹配 ====================
// O(VE), 1-indexed
// n: 左部节点数, m: 右部节点数
// adj[u]: 左部 u 能连到的右部节点列表
// matchR[v]:  右部 v 当前匹配的左部, 0=未匹配
// matchL[u]: 左部 u 当前匹配的右部, 0=未匹配
// vis: 每轮 DFS 的去重标记

// 按照便利顺序, 能匹配就直接匹配上, 匹配不上, 直接让前面的的点回退到能匹配上为止

int n, m;
vector<vector<int>> adj;
vector<int> matchL, matchR, vis;

bool dfs(int u) {
  for (int v : adj[u]) {
    if (vis[v]) continue;
    vis[v] = 1;
    if (!matchR[v] or dfs(matchR[v])) {
      matchR[v] = u;
      matchL[u] = v;
      return true;
    }
  }
  return false;
}

int hungarian() {
  matchR.assign(m + 1, 0);
  matchL.assign(n + 1, 0);
  int ans = 0;
  for (int u = 1; u <= n; ++u) {
    vis.assign(m + 1, 0);
    if (dfs(u)) ++ans;
  }
  return ans;
}

void solve() {
  int n, m;
  cin >> n >> m;
  auto g = vector<vector<int>>(n + 1);
  for (int i = 1; i <= m; i++) {
    int u, v;
    cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  }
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