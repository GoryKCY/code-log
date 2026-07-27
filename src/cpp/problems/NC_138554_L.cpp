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

class Trie {
 public:
  int n, cnt_node = 0;
  vector<int> cnt;
  vector<int> end;
  vector<array<int, 64>> trie;

 public:
  Trie(int _n = 0) : n(_n) {
    cnt.assign(n + 1, 0);
    end.assign(n + 1, 0);
    trie.assign(n + 1, {});
  }

  static int to(char c) {
    if (c <= '9') return c - '0';
    if (c <= 'Z') return c - 'A' + 10;
    if (c <= 'z') return c - 'a' + 36;
    return 0;  
  }

  void insert(string s) {
    int p = 0;
    for (char ch : s) {
      int c = to(ch);
      if (!trie[p][c]) {
        trie[p][c] = ++cnt_node;
        trie[cnt_node].fill(0);
        cnt[cnt_node] = 0;
        end[cnt_node] = 0;
      }
      p = trie[p][c];
      cnt[p]++;
    }
    end[p]++;
  }

  int ask(string s) {
    int p = 0;
    for (char ch : s) {
      int c = to(ch);
      if (!trie[p][c]) return 0;
      p = trie[p][c];
    }
    return end[p];
  }

  bool pre(string s) {
    int p = 0;
    for (char ch : s) {
      int c = to(ch);
      if (!trie[p][c]) return false;
      p = trie[p][c];
    }
    return cnt[p] >= end[p];
  }

  void erase(string s) {
    int del = ask(s);
    if (del == 0) return;
    int p = 0, parent = 0, last_c = 0;
    for (char ch : s) {
      int c = to(ch);
      parent = p;
      last_c = c;
      p = trie[p][c];
      cnt[p] -= del;
      if (cnt[p] == 0) {
        trie[parent][last_c] = 0;
        return;
      }
    }
    end[p] = 0;
  }

  void clear() {
    trie[0].fill(0);
    cnt[0] = 0;
    end[0] = 0;
    cnt_node = 0;
  }
};

const int N = 2e5 + 10;

void solve() {  
  int n; cin >> n;

  Trie T(N);
  for (int i = 1; i <= n; i ++) {
    int op; cin >> op; 
    if (op == 1) {
      string s; cin >> s;
      T.insert(s);
      cout << T.ask(s) << "\n";
    } else if (op == 2) {
      string s; cin >> s;
      cout << (T.pre(s) ? "YES" : "NO") << "\n";
    } else {
      string s; cin >> s;
      T.erase(s);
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
