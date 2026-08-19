#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll vis1[200009], vis2[200009];
ll a[200009], b[200009];
ll f1[200009], f2[200009];
ll mp[200009];
ll pa[200009], pb[200009];
ll ans[200009];
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  ll tt = 1;
  // cin>>tt;
  while (tt--) {
    ll n;
    cin >> n;
    ll p1 = 1, p2 = 1;
    ll x;
    cin >> x;
    for (ll i = 1; i <= 2 * n; i++) {
      f1[i] = f2[i] = 1e18;
    }
    f2[0] = f1[0] = n + 1;
    ll p01, p02;
    ll g = 1;
    for (ll i = 1; i <= n; i++) {
      cin >> a[i];
      pa[a[i]] = i;
      if (a[i] == x) {
        p01 = i;
        vis1[x] = 1;
        f1[1] = min(i, f1[1]);
      }
    }
    for (ll i = 1; i <= n; i++) {
      cin >> b[i];
      pb[b[i]] = i;
      if (b[i] == x) {
        p02 = i;
        vis1[x] = 1;
        f2[1] = min(i, f2[1]);
      }
    }
    ll ok = 1;
    for (ll i = p01 + 1; i <= n; i++) {
      mp[a[i]]++;
    }
    ll cnt = 0;
    for (ll i = p02 + 1; i <= n; i++) {
      mp[b[i]]++;
      if (mp[b[i]] == 2) {
        ok = 0;
      }
    }
    if (ok == 0) {
      cout << "NO\n";
      continue;
    }
    while (1) {
      if (f1[g] == 1 || f2[g] == 1) {
        break;
      }
      ll g1 = g + 1;
      ll sum = 0;
      for (ll i = f1[g]; i < f1[g - 1]; i++) {
        ll p = pb[a[i]];
        if (p < f2[g]) {
          vis1[b[p]] = g1;
          sum++;
          f2[g1] = min(p, f2[g1]);
        }
      }
      for (ll i = f2[g]; i < f2[g - 1]; i++) {
        ll p = pa[b[i]];
        if (p < f1[g]) {
          vis1[a[p]] = g1;
          sum++;
          f1[g1] = min(p, f1[g1]);
        }
      }
      if (sum == 0) {
        ok = 0;
        break;
      } else {
        if (f1[g1] == 1e18) {
          f1[g1] = f1[g];
        }
        if (f2[g1] == 1e18) {
          f2[g1] = f2[g];
        }
      }
      g++;
    }
    for (ll i = 1; i <= g; i++) {
      //	cout<<f1[i]<<" ";
    }  // cout<<"\n";
    for (ll i = 1; i <= g; i++) {
      //	cout<<f2[i]<<" ";
    }  // cout<<"\n";
    //	cout<<vis1[1]<<" "<<vis1[4]<<"\n";
    for (ll i = 1; i <= n; i++) {
      while (vis2[a[p1]]) {
        p1++;
      }
      while (vis2[b[p2]]) {
        p2++;
      }
      if (vis1[a[p1]] && vis1[b[p2]]) {
        if (vis1[a[p1]] < vis1[b[p2]]) {
          cnt++;
          ans[cnt] = b[p2];
          vis2[b[p2]] = 1;
        } else {
          cnt++;
          ans[cnt] = a[p1];
          vis2[a[p1]] = 1;
        }
      } else if (vis1[a[p1]]) {
        cnt++;
        ans[cnt] = b[p2];
        vis2[b[p2]] = 1;

      } else if (vis1[b[p2]]) {
        cnt++;
        ans[cnt] = a[p1];
        vis2[a[p1]] = 1;
      }
      if (cnt == n - 1) {
        break;
      }
    }

    if (ok == 0) {
      cout << "NO\n";
      continue;
    }
    cout << "YES\n";
    for (ll i = 1; i < n; i++) {
      cout << ans[i] << " ";
    }
    cout << "\n";
  }
}
/*
 4 1
  1 2 3 4
  4 3 2 1
 */