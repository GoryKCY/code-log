#include <bits/stdc++.h>
using namespace std;

#define int long long
#define ll long long

string T = "Rounddo";

vector<int> border(const string& p) {
  int m = p.size();
  vector<int> nxt(m, 0);
  for (int i = 1, j = 0; i < m; i++) {
    while (j and p[i] != p[j]) {
      j = nxt[j - 1];
    }
    if (p[i] == p[j]) {
      j++;
    }
    nxt[i] = j;
  }
  return nxt;
}

vector<int> kmp(string& p, string& s) {
  auto nxt = border(p);
  int j = 0, n = (int)s.size(), m = (int)p.size();
  auto res = vector<int>();
  for (int i = 0; i < n; i++) {
    while (j and s[i] != p[j]) {
      j = nxt[j - 1];
    }
    j += (s[i] == p[j]);
    if (j == m) {
      res.push_back(i - m + 1);
      j = nxt[j - 1];
    }
  }

  return res;
}

void solve() {
  string s;
  cin >> s;
  int k;
  cin >> k;
  string t = T;
  for (int i = 0; i < k; i++) {
    t += 'g';
  }

  if ((int)s.size() < (int)t.size()) {
    cout << 0 << "\n";
    return;
  }

  auto res1 = kmp(t, s);
  int m = s.size();
  s = s + s;
  auto res2 = kmp(t, s);

  // for(ll i=0;i<res2.size();i++){cout<<res2[i]<<" ";}
  ll ans = 0;
  ll p = 0;
  int sm = s.size();
  for (ll i = 0; i < m; i++) {

      if (p >= (int)res2.size()) {
        break;
      }
    if (i > res2[p]) {
      p++;
      if (p >= (int)res2.size()) {
        break;
      }
    }
   if (res2[p] + (int)t.size() - 1 <= i + m - 1) {
      ans++;
    }

  }
 cout << ans << "\n";

  // cout << (int)res2.size() - (int)res1.size() << "\n";
}

int32_t main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);

  int tt = 1;
  cin >> tt;
  while (tt--) {
    solve();
  }

  return 0;
}