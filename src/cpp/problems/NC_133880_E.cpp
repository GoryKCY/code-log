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

const int mod = 998244353;

const int N = 1e7;
vector<int> pr;
vector<int> vis(N + 1, 0);
vector<int> ans(N + 1, 1);

void prime(int n) {
  vis[1] = 1;
  for (int i = 2; i <= n; i ++) {
    if(!vis[i]) pr.push_back(i) ;  
    for (const auto& j : pr) {
      if (i * j > n) break; 
      vis[i * j] = 1; 
      if (i % j == 0) break; 
    }
  }
}

void solve() {
  int n, c; cin >> n >> c;
  int base = 1, res = 1;
  for (int i = 1; i <= n; i++) {
    res = res * ans[i] % mod * ((base *= c) %= mod) % mod;
  }

  cout << res << "\n";
}

int32_t main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  prime(N);

  bitset<N + 1> vis;

  for (auto& x : pr) {
    int base = x;
    while (x + base <= N) {
      x += base;
      if (vis[x]) continue;
      vis.set(x);
      ans[x] = ans[x - base] + 1;
    }
  }

  for (int i = 1; i <= 1e3; i++) {
    cout << "i: " << i << ' ' << ans[i] << "\n";
  }

  int tt = 1, _ = 0;
  // std::cin >> tt;
  while (tt-- and ++_)
    // std::cout << "TEST CASE : " << _ << endl,
    solve();

  return 0;
}

// #include <bits/stdc++.h>
// using namespace std;
// typedef long long ll;
// const ll MOD = 998244353;
// ll pri[1000005];
// int prn;
// bitset<10000005> inp;
// ll ans[10000005];
// int main() {
//   ios::sync_with_stdio(0);
//   cin.tie(0);
//   ll n, c;
//   cin >> n >> c;
//   ans[1] = 1;
//   for (int i = 2; i <= n; i++) {
//     if (!inp[i]) {
//       pri[++prn] = i;
//       ans[i] = 1;
//     }
//     for (int j = 1; j <= prn && i * pri[j] <= n; j++) {
//       inp[i * pri[j]] = 1;
//       ans[i * pri[j]] = ans[i] + 1;
//       if (i % pri[j] == 0) break;
//     }
//   }
//   ll fans = 0;
//   pri[0] = 1;
//   for (int i = n; i >= 1; i--) {
//     fans = (fans + pri[ans[i] - 1]) % MOD;
//     fans = fans * c % MOD;
//   }
//   cout << fans << '\n';
//   return 0;
// }