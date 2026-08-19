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

const double one = 1.0;

void solve() {  
  int m, r, c;
  cin >> m >> r >> c;

  int T = min(m + c, m + r);
  if (m + c < m + r) {
    if (c <= m) {
      cout << 1 << "\n";
    } else {
           
    }
  } else {
    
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