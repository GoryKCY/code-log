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

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

const int lim = 1000;

void solve() {
  int n;
  cin >> n;

  vector<int> P(n), Q(n), R(n);

  auto chk = [&]() -> bool {
    for (int i = 0; i < n; i ++) {
      if (P[i] == Q[i] or Q[i] == R[i] or P[i] == R[i]) return false;
    }

    unordered_set<int> s(R.begin(), R.end());
    if (s.size() != n) return false;

    int cr = 0;
    for (int i = n - 1; i >= 0; i --) {
      int x = P[i] + Q[i] + cr;
      if (x % n != R[i]) return false;
      cr = x / n;
    }
    return cr == 0;
  };

  for (int t = 0; t < lim; t ++) {
    iota(P.begin(), P.end(), 0);
    shuffle(P.begin(), P.end(), rng);
    iota(Q.begin(), Q.end(), 0);
    shuffle(Q.begin(), Q.end(), rng);

    int cr = 0;
    for (int i = n - 1; i >= 0; i --) {
      int x = P[i] + Q[i] + cr;
      R[i] = x % n;
      cr = x / n;
    }

    if (chk()) {
      for (int i = 0; i < n; i ++) cout << P[i] << " \n"[i == n - 1];
      for (int i = 0; i < n; i ++) cout << Q[i] << " \n"[i == n - 1];
      for (int i = 0; i < n; i ++) cout << R[i] << " \n"[i == n - 1];
      return;
    }
  }

  cout << -1 << "\n";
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

  // int a = 6 * 5 * 4 * 3 * 2 * 1;
  // cout << (a * a) << "\n";
  return 0;
}