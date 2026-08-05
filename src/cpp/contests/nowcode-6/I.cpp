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

void solve(int n, int d) {  
  int ans = 0;

  cout << "?///////////////////////////////////////////////////////////////////////////////////////////?\n";

  cout << d << "\n";

  auto f = [&](int x) -> int {return __builtin_popcountll(x);};

  for (int i = 0; i <= n; i++) {
    int t = f(i) + f(i + d);
    cout << "i:: " << i << " \n";
    cout << "f(i) + f(i + d):: " << (f(i) + f(i + d)) * (f(i) + f(i + d)) << "\n";
    cout << "f(i) - f(i + d):: " << (f(i) - f(i + d)) * (f(i) - f(i + d)) << "\n";
    
    // cout << "f(i + d):: " << f(i + d) << "\n";
    // cout << "i:: " << i << " ";
    // ans += t;
  }

  // cout << "ans: " << ans << "\n";
} 
    
int32_t main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  
  int tt = 1, _ = 0;
  // std::cin >> tt;
  while (tt-- and ++_) {
    // std::cout << "TEST CASE : " << _ << endl,
    for (int d = 1; d <= 10; d++) {
      solve(10, d);
    }
  }

    // solve();

  return 0;
} 

/*
  // auto cal1 = [&](int L) -> int{
  //   int res = 0;
  //   for (int i = 0; i <= L; i ++) {
  //     res += __builtin_popcount(i);
  //   }

  //   return res;
  // };

  // auto cal2 = [&](int L) -> int{
  //   int res = 0;
  //   for (int i = 0; i <= L; i ++) {
  //     int r = __builtin_popcount(i);
  //     res += r * r;
  //   }

  //   return res;
  // };

  // for (int i = 0 ; i <= 10; i ++) {
  //   int ans = cal2(1 << i);
  //   cout << i << ' ' << ans << "\n";
  // }
*/