// @Author : GoryK
#include <bits/stdc++.h>
using namespace std;

#define int long long

#ifdef LOCAL
  #include "__DEBUG_TOOL.h"
#else 
  #define dbug(...)
#endif

// REGISTER_REFLECT()

const int N = 26;

void solve() {  
  auto z_func = [&](const string& s) -> vector<int> {
    int n = (int) s.size();
    vector<int> z(n, 0);
    for (int i = 1, l = 0, r = 0; i < n; i ++) {
      if (i <= r) {
        z[i] = min(r - i + 1, z[i - l]);
      }
      while (i + z[i] < n and s[z[i]] == s[i + z[i]]) {
        z[i] ++;
      }
      if (i + z[i] - 1 > r) {
        l = i;
        r = i + z[i] - 1;
      }
    }
    return z;
  };

  string s; cin >> s;
  int n = (int)s.size();
  auto z = z_func(s);

  vector<int> pred(N);
  for (int i = 1; i < n; i ++) {
    int len = (int)z[i];
    int S = s[len] - 'a';
    if (i + len >= n) {
      cout << 0 << "\n";
      return;
    }
    int T = s[i + len] - 'a';
    // assert(i + len < n);
    pred[T] |= (1 << S);
  }

  int FULL = (1 << N);
  auto dp = vector<uint32_t>(FULL, 0);
  dp[0] = 1;
  for (int mask = 0; mask < FULL; mask ++) {
    for (int i = 0; i < N; i ++) {
      int b = i;
      if (mask >> b & 1) {
        int pre_mask = mask ^ (1 << b);
        if ((pred[i] & pre_mask) == pred[i]) {
          dp[mask] = dp[mask] + dp[pre_mask];
        }
      }
    }
  }

  cout << dp[FULL - 1]<< "\n";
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