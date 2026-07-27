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
  int n, m; cin >> n >> m;
  vector<vector<int>> g(n + 1);
  for (int i = 2; i <= n; i++) {
    int f; cin >> f;
    g[f].push_back(i);
    g[i].push_back(f);
  }

  auto dep = vector<int>(n + 1, 0);
  auto dfs = [&](auto&& sef, int u, int f, int s) -> void {
    dep[u] = s;
    for (int& v : g[u])
      if (v != f) sef(sef, v, u, s + 1);
  };

  dfs(dfs, 1, 0, 0);

  auto d = vector<int>(n + 1, 0);
  std::iota(d.begin(), d.end(), 0LL);
  std::sort(d.begin() + 1, d.end(), [&](int i, int j) {
    return dep[i] > dep[j];
  });

  using pii = pair<int, int>;
  vector<set<pii, greater<pii>>> cons(n + 1);
  for (int i = 2; i <= n; i++) {
    cons[i].insert(pair(0, 1));
  }

  for (int i = 1; i <= m; i++) {
    int u, v;
    cin >> u >> v;
    cons[u].insert(pair(dep[v], v));
  }

  g.assign(n + 1, {});
  for (int i = 1; i < n; i++) {
    auto it = cons[d[i]].begin();
    int u = d[i], v = it->second;
    g[u].push_back(v); g[v].push_back(u); cons[u].erase(it);
    if (cons[u].size() > cons[v].size()) 
      cons[v].swap(cons[u]);
    cons[v].insert(cons[u].begin(), cons[u].end());
  }

  dfs(dfs, 1, 0, 0);
  cout << accumulate(dep.begin(), dep.end(), 0LL) << "\n";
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

// /*
// 一个初级的贪心思路就是, 对于每个点的 全部限制(展开所有的限制闭包)
// 他一定会选择 限制中的深度上界 + 1 来继承 成为其儿子

// 满足闭包性质的意思就是, 约束关系其实是可以嵌套的,
// 一个节点的 祖先, 对于他的父节点来说, 这些祖先里面除去 父节点本身, 剩下的 也是
// 父节点的祖先 那么 从这个角度考虑 很容易想到 对于深度从 大到小的 闭包传递, 用
// | 的方式传递, 我目前只能想到这里 那么就是每个节点维护一个闭包,
// 对于所有的限制我们按照 深度拍序, 对有限制的, 深度最深的节点,
// 找到这个节点深度最大的父亲, 然后向上传递闭包

// 那么我先来说一个 暴力操的思路
// 对每个节点开一个 5e5 的 bitset
// 先计算每个节点的原树的深度
// 对于 1 直接连接的点来说, 他们的 biset 第一位 是 1, 其他的点, 直接初始化成
// 其祖先中直连 1 的点

// 然后正常读入限制
// 然后我们按照原树中 dep 的顺序进行 传递闭包, 每个点再维护一个 堆(一个 set
// greater<int>) 处理点的时候, 从 找到 setbegin 把他当做父亲, 再把当前的 bitset
// 除掉这个父亲, 让父亲的 biset | curbitset 

// 这样最后能得到一个 fa 数组, 然后统计一遍深度即可
// 这样还是 (n ^ 2) * logn 的, 我们可以用启发式合并优化到 n * (logn ^ 2)
// */

// // @Author : GoryK
// #include <bits/stdc++.h>
// using namespace std;

// #define int int64_t

// #ifdef LOCAL
//   #include "__DEBUG_TOOL.h"
// #else 
//   #define dbug(...)
// #endif

// // REGISTER_REFLECT()

// class DSU {
//  public:
//   vector<int> f, siz, dis; 
//  public:  
//   DSU(int n) {
//     f.resize(n);
//     iota(f.begin(), f.end(), 0);
//     siz.assign(n, 1);
//     dis.assign(n, 0);
//   }
  
//   int find(int x) {
//     if (x != f[x]) {
//       int ffx = find(f[x]);
//       f[x] = ffx;
//     }
//     return f[x];
//   }
  
//   bool same(int x, int y) {
//     return find(x) == find(y);
//   }
  
//   bool merge(int x, int y) {
//     int fx = find(x);
//     int fy = find(y);
//     if (fx == fy) {
//       return false;
//     }
//     f[fx] = fy;
//     siz[fy] += siz[fx];
//     return true;
//   }
  
//   int size(int x) {
//     return siz[find(x)];
//   }
// };

// void solve() {
//   int n, m; cin >> n >> m;
//   for (int i = 2; i <= n; i ++) {
//     int f; cin >> f;
//   }

//   vector<vector<int>> req(n + 1);
//   for (int i = 1; i <= m; i ++) {
//     int u, v; cin >> u >> v;
//     req[v].push_back(u);
//   }

//   DSU dsu(n + 1);
//   int ans = 0;
//   for (int i = n; i >= 2; i--) {
//     for (int u : req[i]) 
//       dsu.merge(i, u);
//     ans += dsu.size(i);
//   }
//   cout << ans << "\n";
// }

// /*
// 由题目条件可以证得 新树每个节点的的深度一定小于等于原来树的深度
// 所以直接按照深度排序处理即可(本质上也就是个 topo) 还是熟悉的依赖处理
// 然有一个重要的公式 树的深度和等于每个点的祖先之合, 那么均摊的来看, 
// 每个点被作为祖先的贡献次数之合, 也是深度答案
// 也就是每个点的子树大小之合 也是答案
// */

// int32_t main() {
//   std::ios::sync_with_stdio(false);
//   std::cin.tie(nullptr);
//   std::cout.tie(nullptr);
  
//   int tt = 1, _ = 0;
//   // std::cin >> tt;
//   while (tt -- and ++ _)
//     // std::cout << "TEST CASE : " << _ << endl,
//     solve();

//   return 0;
// }