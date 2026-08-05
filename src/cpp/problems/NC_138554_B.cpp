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
  int x, y;
  cin >> x >> y;
  int ans = 0;

  for (int l = 1, r; l <= min(x, y); l = r + 1) {
    r = min(y, x / (x / l));
    ans += (x / l) * (r - l + 1);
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