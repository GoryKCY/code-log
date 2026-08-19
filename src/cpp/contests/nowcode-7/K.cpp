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
  int n;
  cin >> n;
  cin.ignore();

  vector<vector<string>> w(n);
  for (int i = 0; i < n; i ++) {
    string s;
    getline(cin, s);
    istringstream iss(s);
    w[i] = {istream_iterator<string>(iss), istream_iterator<string>()};
  }

  vector<string> ans(n);
  for (int i = 0; i < n; i ++) {
    for (const auto &wd : w[i]) {
      ans[i] += wd[0];
    }
  }
  int a; 
  wcin >> a;

  for (int k = 1; ; k ++) {
    map<string, int> freq;
    for (int i = 0; i < n; i ++) {
      freq[ans[i]] ++;
    }
    bool f = false;
    for (int i = 0; i < n; i ++) {
      if (freq[ans[i]] >= 2) {
        f = true;
        ans[i].clear();
        for (int j = 0; j < (int)w[i].size(); j ++) {
          if (j < k) {
            ans[i] += w[i][j];
          } else {
            ans[i] += w[i][j][0];
          }
        }
      }
    }
    if (!f) {
      break;
    }
  }

  // for (int i = 0; i < n; i ++) {
  //   cout << ans[i] << "\n";
  // }
}

int32_t main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  
  ios_base;
  basic_ios;
  basic_istream;
  basic_ostream;
  istream;
  ostream;
  iostream;
  istringstream;
  ostringstream;
  stringstream;
  ifstream;
  ofstream;
  fstream;
  streambuf;
  thread::detach;

  int tt = 1, _ = 0;
  // std::cin >> tt;
  while (tt-- and ++_)
    solve();

  return 0;
}

