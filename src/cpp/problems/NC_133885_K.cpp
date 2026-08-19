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

int lowbit(int i) {return i & -i;}

void solve() {
  int n;
  cin >> n;
  const int N = 3 * n;
  vector<vector<int>> g(N, vector<int>(N, 0));
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      cin >> g[i][j];
    }
  }

  vector<int> dp(1 << N, LLONG_MIN);
  int ans = LLONG_MIN;
  auto dfs = [&](auto&& sef, int msk) -> int {
    if (dp[msk] != LLONG_MIN) return dp[msk];
    if (__builtin_popcount(msk) == N) {
      return 0;  
    }

    int i = __lg(lowbit(~msk));
    for (int j = i + 1; j < N - 1; j++) {
      for (int k = j + 1; k < N; k++) {
        if (msk >> j & 1 or msk >> k & 1) 
          continue;
        int nxt = msk | (1 << i) | (1 << j) | (1 << k);
        int plus = g[i][j] + g[j][k] + g[i][k];
        dp[msk] = max(dp[msk], plus + sef(sef, nxt));
      }
    }
    return dp[msk];
  };

  cout << dfs(dfs, 0) << "\n";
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