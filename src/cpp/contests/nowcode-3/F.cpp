// @Author : GoryK
#include <bits/stdc++.h>
using namespace std;

#define int int64_t

#ifdef LOCAL
#include "__DEBUG_TOOL.h"
#else
#define dbug(...)
#endif
using ll = long long;
ll mod=998244353;
// REGISTER_REFLECT()
ll st[35][700][700];

ll fc[30];
ll a[200009];
ll b[200009][11];
ll n, m;
ll f1(ll x) {
  ll ok = 1;
  for (ll i = 1; i < n; i++) {
    if (b[x][i] == b[x][i + 1]) {
      ok = 0;
    }
  }
  return ok;
}
ll f2(ll x1, ll x2) {
  ll ok = 1;
  for (ll i = 1; i <= n; i++) {
    if (b[x1][i] == b[x2][i]) {
      ok = 0;
    }
  }
  return ok;
}
ll g[30];
int32_t main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  int tt = 1, _ = 0;
  // std::cin >> tt;
  while (tt-- and ++_) {
    cin >> n >> m;

    fc[0] = 1;
    for (ll i = 1; i <= n; i++) {
      fc[i] = 3 * fc[i - 1];
    }

    ll x = fc[n];

    for (ll i = 0; i < x; i++) {
      ll c1 = 0;
      ll xi = i;
      while (xi) {
        c1++;
        g[c1] = xi % 3;
        xi /= 3;
      }
      for (ll j = 1; j <= n; j++) {
        b[i][j] = g[c1];
        if (c1 > 0) {
          c1--;
        }
      }
    }

    ll k = 0;
    for (ll i = 0; i < x; i++) {
      if (f1(i)) {
        k++;
        a[k] = i;
      }
    }
ll sum=0;
    vector<vector<ll>> z(k + 10);
    for (ll i = 1; i <= k; i++) {
      for (ll j = 1; j <= k; j++) {
        if (f2(a[i], a[j])) {
          z[i].push_back(j);sum++;
        }
      }
    }
cout<<sum;
    for (ll i = 1; i <= k; i++) {
      st[0][i][i]=1;
    }
    for (ll i = 1; i <= 30; i++) {
     {for(ll j=1;j<=k;j++)
      {
for(ll h=1;h<=k;h++)
{
st[i][j][h]+=st[i-1][j][o1]*st[i-1][o2][h];
st[i][j][h]%=mod;
}
      }
     }
  }
  }
  return 0;
}