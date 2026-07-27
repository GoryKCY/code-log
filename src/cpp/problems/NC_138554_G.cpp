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

const int N = 4e6;
const int K = 2e3;

class SegTree {
 public:
  int n;
  vector<int> mn, cnt, tag;

 public:
  SegTree(int _n = 1) : n(_n) {
    cnt.assign(n << 2 | 1, 0);
    tag.assign(n << 2 | 1, 0);
    mn.assign(n << 2 | 1, 0);
    build(1, 1, n);
  }

  void build(int i, int l, int r) {
    cnt[i] = r - l + 1;
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
  }

  void put(int i, int v) {
    mn[i] += v;
    tag[i] += v;
  }

  void push(int p) {
    if (tag[p]) {
      put(p << 1, tag[p]);
      put(p << 1 | 1, tag[p]);
      tag[p] = 0;
    }
  }

  void pull(int p) {
    mn[p] = min(mn[p << 1], mn[p << 1 | 1]);
    cnt[p] = 0;
    if (mn[p] == mn[p << 1]) cnt[p] += cnt[p << 1];
    if (mn[p] == mn[p << 1 | 1]) cnt[p] += cnt[p << 1 | 1];
  }

  void add(int p, int l, int r, int L, int R, int v) {
    if (L <= l and r <= R) {
      put(p, v);
      return;
    }
    push(p);
    int mid = (l + r) >> 1;
    if (L <= mid) add(p << 1, l, mid, L, R, v);
    if (R > mid) add(p << 1 | 1, mid + 1, r, L, R, v);
    pull(p);
  }

  void add(int l, int r, int v) { add(1, 1, n, l, r, v); }

  int zerocnt() { return mn[1] == 0 ? cnt[1] : 0; }
};

void solve() {
  int n;
  cin >> n;
  using arr4 = array<int, 4>;
  vector<arr4> g(n + 1);

  for (int i = 1; i <= n; i++) {
    cin >> g[i][0] >> g[i][1] >> g[i][2] >> g[i][3];
  }

  vector<SegTree> seg(K + 1, SegTree(K + 1));

  for (int i = 1; i <= n; i++) {
    int r1 = g[i][0], r2 = g[i][1], c1 = g[i][2], c2 = g[i][3];
    for (int r = r1; r <= r2; r++) {
      seg[r].add(c1, c2, 1);
    }
  }

  for (int i = 1; i <= n; i++) {
    int r1 = g[i][0], r2 = g[i][1], c1 = g[i][2], c2 = g[i][3];
    for (int r = r1; r <= r2; r++) {
      seg[r].add(c1, c2, -1);
    }

    int res = 0;
    for (int r = 1; r <= K; r++) {
      res += seg[r].zerocnt();
    }

    cout << res - K << "\n";

    for (int r = r1; r <= r2; r++) {
      seg[r].add(c1, c2, 1);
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