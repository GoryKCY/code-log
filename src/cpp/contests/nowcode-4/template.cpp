#include <bits/stdc++.h>
using namespace std;

#define int long long 
#define ll long long

string T = "Rounddog";

void solve() {
  string s; cin >> s;
  int k; cin >> k;
  string t = T;
  for (int i = 0; i < k; i ++) {
    t += 'g';
  }
  if ((int)s.size() < (int)t.size()) {
    cout << 0 << "\n";
    return ;
  }

  s = s + s;
  auto it = s.find(t);
  if (it == string::npos) {
    cout << 0 << "\n";
  }

  cout << s.size() - t.size() << "\n";
}

int32_t main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);

  int tt = 1;
  // cin >> tt;
  while (tt --) {
    solve();
  }

  return 0;
}