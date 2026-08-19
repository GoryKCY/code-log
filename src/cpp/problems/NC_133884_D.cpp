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
  vector<vector<int>> g(n + 1);
  for (int i = 1; i < n; i++) {
    int u, v; cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  }

  unordered_map<int, int> dep, fa, son; {
    auto dfs = [&](auto&& sef, int u, int f, int s) -> void {
    dep[u] = s; fa[u] = f; son[u] = 1;
    for (auto& v : g[u]) if (v != f) {
        sef(sef, v, u, s + 1);
        son[u] += son[v];
      }
    };
  
    dfs(dfs, 1, 0, 0);
  }

  // dbug(son);

  using pii = pair<int, int>;
  vector<int> X(m + 1, 0), T(m + 1, 0);
  unordered_map<int, vector<pii>> ump;
  for (int i = 1; i <= m; i++) {
    cin >> X[i] >> T[i];
    ump[X[i]].push_back(pii(T[i] + dep[X[i]], i));
  }

  vector<unordered_map<int, int>> dp(n + 1);

  auto a = vector<int>(n + 1, 0);
  iota(a.begin(), a.end(), 0LL);
  sort(a.begin() + 1, a.end(), [&](int i, int j) {
    return dep[i] > dep[j];
  });

  for (int i = 1; i <= n; i++) {
    int u = a[i], mx_sz = -1, mx_v = 0;
    for (int& v : g[u]) {
      if (v == fa[u]) continue;
      if (mx_sz < son[v]) {
        mx_sz = son[v];
        mx_v  = v; 
      }
    }
    
    dp[u] = std::move(dp[mx_v]);
    unordered_map<int, int> bad;
    for (int& v : g[u]) {
      if (v == fa[u] or v == mx_v) continue;
      for (auto& [t, p] : dp[v]) {
        if (bad.count(t)) continue;
        if (dp[u].count(t)) {
          bad[t] = 1;
          dp[u].erase(t);
        } else {
          dp[u][t] = p;
        }
      }
    }

    if (ump.count(u) == 0) continue;
    for (auto& [t, p] : ump[u]) {
      if (bad.count(t)) continue;
      if (dp[u].count(t)) {
        bad[t] = 1;
        dp[u].erase(t);
      } else {
        dp[u][t] = p;
      }
    }
  }

  vector<int> ans(m + 1, 0);
  for (auto& [t, p] : dp[1]) {
    ans[p] = 1;
  }

  for (int i = 1; i <= m; i ++) {
    cout << ans[i];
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