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


const int N = 2e5 + 10;

void solve() {  
  int n; cin >> n;

  Trie T(N);
  for (int i = 1; i <= n; i ++) {
    int op; cin >> op; 
    if (op == 1) {
      string s; cin >> s;
      T.insert(s);
      cout << T.ask(s) << "\n";
    } else if (op == 2) {
      string s; cin >> s;
      cout << (T.ask(s) ? "YES" : "NO") << "\n";
    } else {
      string s; cin >> s;
      T.erase(s);
    }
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

