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

class ST {
 private:
  vector<vector<int>> st;
  function<int(int, int)> f;

 public:
  ST(const vector<int>& vec, auto func) : f(func) {
    int n = vec.size() - 1, exp = __lg(n);
    st.assign(exp + 2, vector<int>(n + 1));
    for(int i = 1; i <= n; i ++) st[0][i] = vec[i]; 
    for(int j = 1; j <= exp; j ++) {
      for(int i = 1; i + (1 << j) - 1 <= n; i ++) {
        st[j][i] = f(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
      }
    }
  } 

  int ask(int l, int r) {
    if (l > r) { cerr << "wrong query" << endl; return -1; }
    int j = __lg(r - l + 1);
    return f(st[j][l], st[j][r - (1 << j) + 1]);
  }
};

void solve() {  
  int n; cin >> n;
  auto a = vector<int>(n + 1, 0);
  for (int i = 1; i <= n; i ++) {
    cin >> a[i];
  }

  auto t = a;
  for (int i = 1; i <= n; i++) {
    t[i] = max(t[i - 1], t[i] + i - 1);
  }

  // dbug(t);

  int ans = 0, p = 1;
  while (1) {
    p = t[p];
    ans = max(ans, p);
    if (p <= n and ans >= t[p]) break;
    else if (p > n) break;
  }

  cout << min(ans, n) << "\n";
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