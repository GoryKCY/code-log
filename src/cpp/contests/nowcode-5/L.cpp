#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll a[5009][5009];
ll b[5009][5009];
ll c[100009];
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  ll tt = 1;
  cin >> tt;
  while (tt--) {
    ll n, m;
    cin >> n >> m;
    ll mx = 0, mn = 1e18;
    ll sum = 0;
    for (ll i = 1; i <= n; i++) {
      for (ll j = 1; j <= m; j++) {
        cin >> a[i][j];
        sum += a[i][j];
        mx = max(mx, a[i][j]);
        mn = min(mn, a[i][j]);
      }
    }

    
    if (mn == mx) {
      cout << "0\n";
      continue;
    }
    if (n == 1 || m == 1) {
      cout << "-1\n";
      continue;
    }
    if (a[1][1] != a[n][m]) {
      cout << "-1\n";
      continue;
    }


    ll y = sum - a[1][1] * n * m;
    if (y % (n * m + 1 - n - m)) {
      cout << "-1\n";
      continue;
    }
    ll cnt = y / (n * m + 1 - n - m);
    ll tg = cnt + a[1][1];
    ll ok = 1;
    for (ll i = 1; i <= n; i++) {
      for (ll j = 1; j <= m; j++) {
        b[i][j] = tg - a[i][j];
        c[i + j] += b[i][j];
        if (b[i][j] < 0) {
          ok = 0;
        }
      }
    }

    ll mn1 = 1e18, mx1 = -1e18;
    for (ll i = 2; i <= n + m; i++) {
      mn1 = min(mn1, c[i]);
      mx1 = max(mx1, c[i]);
    }
    if (mn1 != mx1) {
      ok = 0;
    }
    for (ll i = 1; i <= n; i++) {
      for (ll j = 1; j <= m; j++) {
        if (i == 1 && j == 1) {
          continue;
        }
        if (b[i][j] > b[i - 1][j] + b[i][j - 1]) {
          ok = 0;
        }
      }
    }

    if (ok == 0) {
      cout << "-1\n";
      continue;
    }
    cout << cnt << "\n";
  }
}
/*
  y= sum-x*(n*m)
  z=y/(n*m-n-m);
  y%(n*m-m-n)==0
  k*(n+m-3)+sum-2*x==(x+k)*(n*m-2)
  k*(n+m-n*m-1)==x*n*m-sum


  2

  2 3
  1 1 1
  2 2 1
  3 2
  1 2
  2 2
  2 1
 */