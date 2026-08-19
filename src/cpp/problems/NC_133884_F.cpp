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

using arr = array<int, 4>;

// DSU
class DSU {
 public:
  vector<int> f, siz, dis; 
 public:  
  DSU(int n) {
    f.resize(n);
    iota(f.begin(), f.end(), 0);
    siz.assign(n, 1);
    dis.assign(n, 0);
  }
  
  int find(int x) {
    if (x != f[x]) {
      int ffx = find(f[x]);
      f[x] = ffx;
    }
    return f[x];
  }
  
  bool same(int x, int y) {
    return find(x) == find(y);
  }
  
  bool merge(int x, int y) {
    int fx = find(x);
    int fy = find(y);
    if (fx == fy) {
      return false;
    }
    f[fx] = fy;
    siz[fy] += siz[fx];
    return true;
  }
  
  int size() {
    unordered_map<int, int> ump;
    for (int i = 1; i <= n; i++) {
      ump[find(i)] = 1;
    }
    return (int)ump.size();
  }

  int size(int x) {
    return siz[find(x)];
  }

  // 得到区块的左右端点信息
};

void solve() {
  int n; cin >> n;
  vector<int> a(n + 1);
  for (int i = 1; i <= n; i++) {
    cin >> a[i];
  }
  
  bool f = false;
  // l, r, minCol
  vector<arr> Info(n + 1, {});
  for (int i = 1; i <= n; i++) {
    Info[i] = {i, i, a[i], 0};
  }

  unordered_map<int, int> cand;
  for (int i = 2; i <= n; i++) {
    bool tmp_f = (a[i] - a[i - 1] == 1 or a[i - 1] - a[i] == 1);
    f |= tmp_f;
    if (tmp_f) {
      cand[i] = 1;
    }
  }

  // 联通块信息: 连通块编号范围(i_1, i_2), 连通块左下角(x, y), 
  DSU dsu(n + 1);
  while (f) {
    // 存新生成的连通块的下标范围
    vector<arr> merged;
    for (int i = 0; i < (int)cand.size(); i++) {
      int L = Info[dsu.find(i)][0], R = Info[dsu.find(i)][1];
      int mx1 = 0, mx2 = 0; // 最大的自身块代价 + 最大合并代价 
      
    }
    
    // 遍历 merged 内部的所有连通块, 更新 f 和 cand
    cand.clear();
    for (auto& [l, r, lwrCol, _] : merged) {
      auto [l1, r1, lwrCol1, _] = Info[dsu.find(l - 1)];
      if (lwrCol - lwrCol1 == l - l1) {
        cand[l] = 1;
      }

      auto [l2, r2, lwrCol2, _] = Info[dsu.find(r + 1)];
      if (lwrCol2 - lwrCol == l2 - l) {
        cand[r + 1] = 1;
      }
    }
  }

  if ((int)dsu.size() != 1) {
    cout << -1 << "\n";
    return;
  }

  cout << Info[1][3] << "\n";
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
