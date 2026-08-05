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

const int N = 100;

void solve() {
  map<int, int> G;
  map<int, set<int>> memo;
  memo[1] = {0, 1};

  auto g = [&](int x) -> int {
    set<int> s; s.insert(0);
    for (int i = 2; i * i <= x; i ++) {
      if (x % i == 0) {
        int a = i, b = x / i;
        for (int v : memo[a]) {
          s.insert(G[b] * v);
        }
        for (int v : memo[b]) {
          s.insert(G[a] * v);
        }
      }
    }
    memo[x] = s;
    for (int i = 1; i <= x; i++) {
      if (!s.count(i)) {
        return i;
      }
    }
  };

  for (int i = 2; i <= N; i++) {
    G[i] = g(i);
  }

  // dbug(G);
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
