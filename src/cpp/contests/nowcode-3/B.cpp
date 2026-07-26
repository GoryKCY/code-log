#ifdef __GNUC__
  #pragma GCC optimize("fast-math") 
  #pragma GCC optimize("Ofast, unroll-loops")
  #pragma GCCtarget("avx2")
#endif

// @Author : GoryK
#include <bits/stdc++.h>
using namespace std;

#define int int64_t

#ifdef LOCAL
#include "__DEBUG_TOOL.h"
#else
#define dbug(...)
#endif
const int mod = 998244353;
const int N = 2e6 + 1;

vector<int> fact(N);
void init() {
  fact[0] = fact[1] = 1;
  for (int i = 2; i <= N - 1; i++) fact[i] = (fact[i - 1] * i) % mod;
}

int fp(int x, int p) {
  int res = 1, base = x;
  while (p) {
    if (p & 1) (res *= base) %= mod;
    (base *= base) %= mod, p >>= 1;
  }
  return res;
}

int inv(int x) { return fp(x, mod - 2); }

int cmb(int n, int k) {
  if (k < 0 || k > n) return 0;
  return 1LL * fact[n] % mod * inv(fact[k]) % mod * inv(fact[n - k]) % mod;
}

// REGISTER_REFLECT()

string bit(int x) {
  return bitset<10>(x).to_string().substr(10 - __lg(x) - 1);
}

using pii = pair<int, int>;
auto dijkstra = [&](int s, vector<vector<pii>>& adj, vector<int>& vis, vector<int>& dis) -> void {
  priority_queue<pii, vector<pii>, greater<pii>> pq; pq.push({0, s}); dis[s] = 0;
  while (!pq.empty()) {
    auto [w, u] = pq.top(); pq.pop();
    if (vis[u]) continue; vis[u] = 1;
    for(auto &[v, ww] : adj[u]) if (dis[v] > w + ww) {
      dis[v] = w + ww, pq.emplace(pair(dis[v], v));
    }
  }
};

void solve() {
  int n, m, c, a, b;
  cin >> n >> m >> c >> a >> b;
  if ((m - n) % c != 0 || n > m) {
    cout << 0 << "\n";
    return;
  }

  // cout << bit(mod) << '\n';
  // cout << bit(-mod) << "\n";

  int k = (m - n) / c;
  int ans = cmb(m, k) % mod * n % mod * inv(m) % mod * fp(a, k) % mod * inv(fp(b, k)) % mod *
            fp(b - a, m - k) % mod * inv(fp(b, m - k)) % mod;
  cout << ans << "\n";
  
}

int32_t main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  init();
  cout<<fp(3,18);
  int tt = 1, _ = 0;
  std::cin >> tt;
  while (tt-- and ++_)
    // std::cout << "TEST CASE : " << _ << endl,
   // solve();

  return 0;
}