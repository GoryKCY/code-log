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

struct Info {
  int mx1 = 0;
  int mx2 = 0;
  Info() = default;
  Info(int x1, int x2) {
    mx1 = x1;
    mx2 = x2;
  }
};

class SGT {
 public:
  int n;
  vector<Info> seg;

  SGT(int _n = 0) : n(_n) { seg.assign(4 * n + 1, Info()); }

  SGT(const vector<int> &a) : n(a.size() - 1) {
    seg.assign(4 * n + 1, Info());
    build(1, 1, n, a);
  }

  void build(const vector<int> &a) { build(1, 1, n, a); }
  void upd(int pos, int v) { upd(1, 1, n, pos, v); }
  Info ask(int l, int r) { return ask(1, 1, n, l, r); }

 private:
  void pull(int p) {
    seg[p].mx1 = max(seg[p << 1].mx1, seg[p << 1 | 1].mx1); 
    seg[p].mx2 = min(seg[p << 1].mx1, seg[p << 1 | 1].mx1); 
  }

  void build(int p, int l, int r, const vector<int> &a) {
    if (l == r) { seg[p].mx1 = a[l]; return; }
    int m = (l + r) >> 1;
    build(p << 1, l, m, a);
    build(p << 1 | 1, m + 1, r, a);
    pull(p);
  }

  void upd(int p, int l, int r, int pos, int v) {
    if (l == r) { seg[p].mx1 = v; return; }
    int m = (l + r) >> 1;
    if (pos <= m) upd(p << 1, l, m, pos, v);
    else          upd(p << 1 | 1, m + 1, r, pos, v);
    pull(p);
  }

  Info ask(int p, int l, int r, int L, int R) {
    if (L <= l and r <= R) return seg[p];
    int m = (l + r) >> 1;
    Info res = {};
    if (L <= m) {
      auto t = ask(p << 1, l, m, L, R);
      if (res.mx1 < t.mx1) {
        res.mx2 = res.mx1;
        res.mx1 = t.mx1;
      } else if (res.mx2 < t.mx2) {
        res.mx2 = t.mx2;
      }
    }
    if (R > m)  {
      auto t = ask(p << 1 | 1, m + 1, r, L, R);
      if (res.mx1 < t.mx1) {
        res.mx2 = res.mx1;
        res.mx1 = t.mx1;
      } else if (res.mx2 < t.mx2) {
        res.mx2 = t.mx2;
      }
    }
    return res;
  }
};

void solve() {  
  int n, q; cin >> n >> q;
  vector<int> a(n + 1), b(n + 1);
  for (int i = 1; i <= n; i ++) {
    cin >> a[i];
  }

  for (int i = 1; i <= n; i++) {
    cin >> b[i];
  }

  SGT seg_a(a), seg_b(b);
  for (int i = 1; i <= q; i++) {
    int op; cin >> op;
    if (op == 1) {
      int i, x; cin >> i >> x;
      seg_a.upd(i, x);
    } else if (op == 2) {
      int i, x; cin >> i >> x;
      seg_a.upd(i, x);
    } else {
      int l, r; cin >> l >> r;
      auto res_a = seg_a.ask(l, r);
      auto res_b = seg_b.ask(l, r);
      int A = res_a.mx1 + res_a.mx2;
      int B = res_b.mx1 + res_b.mx2;
      int G = __gcd(A, B);
      cout << A / G << ' ' << B / G << "\n";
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