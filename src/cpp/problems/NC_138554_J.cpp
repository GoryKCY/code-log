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

// class SGT {
//  public:
//   int n;
//   vector<int> seg;

//   SGT(int _n = 0) : n(_n) { seg.assign(4 * n + 1, 0); }

//   SGT(const vector<int> &a) : n(a.size() - 1) {
//     seg.assign(4 * n + 1, 0);
//     build(1, 1, n, a);
//   }

//   void build(const vector<int> &a) { build(1, 1, n, a); }
//   void upd(int pos, int v) { upd(1, 1, n, pos, v); }
//   int ask(int l, int r) { return ask(1, 1, n, l, r); }

//  private:
//   void pull(int p) { seg[p] = seg[p << 1] + seg[p << 1 | 1]; }

//   void build(int p, int l, int r, const vector<int> &a) {
//     if (l == r) { seg[p] = a[l]; return; }
//     int m = (l + r) >> 1;
//     build(p << 1, l, m, a);
//     build(p << 1 | 1, m + 1, r, a);
//     pull(p);
//   }

//   void upd(int p, int l, int r, int pos, int v) {
//     if (l == r) { seg[p] = v; return; }
//     int m = (l + r) >> 1;
//     if (pos <= m) upd(p << 1, l, m, pos, v);
//     else          upd(p << 1 | 1, m + 1, r, pos, v);
//     pull(p);
//   }

//   int ask(int p, int l, int r, int L, int R) {
//     if (L <= l and r <= R) return seg[p];
//     int m = (l + r) >> 1, res = 0;
//     if (L <= m) res += ask(p << 1, l, m, L, R);
//     if (R > m)  res += ask(p << 1 | 1, m + 1, r, L, R);
//     return res;
//   }
// };

// void solve() {
//   int n; cin >> n;
//   vector<int> a(n + 1);
//   for (int i = 1; i <= n; i++) {
//     cin >> a[i];
//   }

// }

// int32_t main() {
//   std::ios::sync_with_stdio(false);
//   std::cin.tie(nullptr);
//   std::cout.tie(nullptr);

//   int tt = 1, _ = 0;
//   std::cin >> tt;
//   while (tt-- and ++_)
//     // std::cout << "TEST CASE : " << _ << endl,
//     solve();

//   return 0;
// }

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = 1e18;

struct Node {
  ll mn;
  ll mndp;
  ll lazy;
};
int N;
vector<Node> T;
void build(int p, int l, int r) {
  T[p] = {0, INF, 0};
  if (l == r) return;
  int m = (l + r) >> 1;
  build(p * 2, l, m);
  build(p * 2 + 1, m + 1, r);
}
void apply(int p, ll v) {
  T[p].mn += v;
  T[p].lazy += v;
}
void push(int p) {
  if (T[p].lazy) {
    apply(p * 2, T[p].lazy);
    apply(p * 2 + 1, T[p].lazy);
    T[p].lazy = 0;
  }
}
void pull(int p) {
  Node &L = T[p * 2], &R = T[p * 2 + 1];
  if (L.mn < R.mn) {
    T[p].mn = L.mn;
    T[p].mndp = L.mndp;
  } else if (L.mn > R.mn) {
    T[p].mn = R.mn;
    T[p].mndp = R.mndp;
  } else {
    T[p].mn = L.mn;
    T[p].mndp = min(L.mndp, R.mndp);
  }
}
void Add(int p, int l, int r, int ql, int qr, ll v) {
  if (qr < l || r < ql || ql > qr) return;
  if (ql <= l && r <= qr) {
    apply(p, v);
    return;
  }
  push(p);
  int m = (l + r) >> 1;
  Add(p * 2, l, m, ql, qr, v);
  Add(p * 2 + 1, m + 1, r, ql, qr, v);
  pull(p);
}

void Set(int p, int l, int r, int pos, ll g, ll dpv) {
  if (l == r) {
    T[p] = {g, dpv, 0};
    return;
  }
  push(p);
  int m = (l + r) >> 1;
  if (pos <= m)
    Set(p * 2, l, m, pos, g, dpv);
  else
    Set(p * 2 + 1, m + 1, r, pos, g, dpv);
  pull(p);
}

pair<ll, ll> query(int p, int l, int r, int ql, int qr) {
  if (qr < l || r < ql || ql > qr) return {INF, INF};
  if (ql <= l && r <= qr) return {T[p].mn, T[p].mndp};
  push(p);
  int m = (l + r) >> 1;
  auto A = query(p * 2, l, m, ql, qr), B = query(p * 2 + 1, m + 1, r, ql, qr);
  if (A.first < B.first) return A;
  if (A.first > B.first) return B;
  return {A.first, min(A.second, B.second)};
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    N = n;
    T.assign(4 * (n + 2), {0, INF, 0});
    build(1, 1, n);
    vector<ll> dp(n + 1, INF);
    dp[0] = 0;

    vector<int> maxst, minst;
    unordered_map<int, int> cc;
    cc.reserve(n * 2);
    int L = 1;   
    for (int r = 1; r <= n; r++) {
      auto it = cc.find(a[r]);
      if (it != cc.end()) L = max(L, it->second + 1);
      cc[a[r]] = r;  
      Set(1, 1, n, r, (ll)r, dp[r - 1]);

      while (!maxst.empty() && a[maxst.back()] <= a[r]) {
        int idx = maxst.back();
        maxst.pop_back();
        int lo = maxst.empty() ? 1 : maxst.back() + 1;
        Add(1, 1, n, lo, idx, (ll)a[r] - a[idx]);
      }
      maxst.push_back(r);

      while (!minst.empty() && a[minst.back()] >= a[r]) {
        int idx = minst.back();
        minst.pop_back();
        int lo = minst.empty() ? 1 : minst.back() + 1;
        Add(1, 1, n, lo, idx, (ll)a[idx] - a[r]);
      }
      minst.push_back(r);

      auto [mn, mndp] = query(1, 1, n, L, r);
      if (mn == (ll)r && mndp < INF) dp[r] = mndp + 1;
    }
    cout << dp[n] << "\n";
  }
  return 0;
}