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

const int N = 4e5;

void solve() {  
  int a, b, c;
  cin >> a >> b >> c;
  string x1, x2, y1, y2;
  for (int i = 1; i <= a; i++) {
    x1 += '9';
    x2 += '9';
  }

  y1 += '1'; y2 += '1';
  for (int i = 1; i < b; i++) {
    y1 += '0';
    y2 += '0';
  }

  while ((int)x1.size() < N) {
    x1 += '9';
    y1 += '0';
  } 

  while ((int)x2.size() < N) {
    x2 += '9';
    y2 += '9';
  } 

  cout << x1 << ' ' << y1 << ' ' << x2 << ' ' << y2 << "\n";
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