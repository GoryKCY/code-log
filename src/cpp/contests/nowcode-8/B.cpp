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

const int mod = 998244353;

void solve() {
  int n,m;
  cin>>n>>m;
  vector<int>a(m);
  map<int,int>mp;
  for(int i=0;i<m;i++){
    cin>>a[i];
    mp[a[i]]=1;
  }
  sort(a.begin(),a.end());
  if(a[m-1]>2*n){
    cout<<0<<"\n";
    return;
  }
  vector<vector<int>>dp(n+1,vector<int>(2*n+1));
  dp[0][0]=1;
  for(int i=0;i<=n;i++){
    for(int j=1;j<=2*n;j++){
      if(!dp[i][j-1])continue;
      if(!mp.count(j) and i*2>=j){
        dp[i][j]+=dp[i][j-1];
        dp[i][j]%=mod;
      }
      if((i+1)*2>=j and i+1<=n){
        dp[i+1][j]+=dp[i][j-1];
        dp[i+1][j]%=mod;
      }
    }
  }
  cout<<dp[n][2*n]<<"\n";
}

int32_t main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  int tt = 1, _ = 0;
  std::cin >> tt;
  while (tt-- and ++_)
    // std::cout << "TEST CASE : " << _ << endl,
    solve();

  return 0;
}
// #include <bits/stdc++.h>
// using namespace std;
// using ll = long long;
// using db = long double;
// using pa = pair<ll, ll>;
// db eps = 1e-8;
// // const ll mod=1e9+7;
// const ll mod = 998244353;
// const ll MAX = 2000009;
// ll gcd(ll a, ll b) {
//   while (b) {
//     a %= b;
//     swap(a, b);
//   }
//   return a;
// }

// ll lcm(ll a, ll b) { return a / gcd(a, b) * b; }

// ll ksm(ll a, ll b) {
//   ll res = 1;
//   a %= mod;
//   while (b) {
//     if (b & 1) res = res * a % mod;
//     a = a * a % mod;
//     b >>= 1;
//   }
//   return res;
// }
// ll cf(ll a) { return ksm(a, mod - 2); }

// ll fac[MAX], fc[MAX];

// void init_comb(ll n) {
//   fac[0] = 1;
//   for (ll i = 1; i <= n; i++) fac[i] = fac[i - 1] * i % mod;
//   fc[n] = ksm(fac[n], mod - 2);
//   for (ll i = n - 1; i >= 0; i--) fc[i] = fc[i + 1] * (i + 1) % mod;
// }

// ll C(ll n, ll m) {
//   if (m < 0 || m > n) return 0;
//   return fac[n] * fc[m] % mod * fc[n - m] % mod;
// }
// ll dp[5009][10009];
// ll a[10009];
// ll b[10009], c[10009];
// using lll = __int128;
// int main() {
//   ios::sync_with_stdio(false);
//   cin.tie(nullptr);
//   ll tt = 1;
//   cin >> tt;
//   while (tt--) {
//     ll n;
//     cin >> n;
//     ll m;
//     cin >> m;
//     for (ll i = 1; i <= m; i++) {
//       cin >> a[i];
//     }
//     sort(a + 1, a + m + 1);
//     ll p = 0;
//     for (ll i = 1; i <= 2 * n; i++) {
//       c[i] = a[p];
//       if (i == a[p + 1] && p <= m) {
//         p++;
//       }
//     }
//     ll ans = 0;
//     if (a[m] > 2 * n) {
//       cout << "0\n";
//       for (ll i = 1; i <= 2 * n; i++) {
//         a[i] = c[i] = 0;
//       }
//       continue;
//     }
//     for (ll i = 1; i <= n; i++) {
//       for (ll j = 1; j <= 2 * n; j++) {
//         dp[i][j] = 0;
//       }
//     }
//     for (ll i = 1; i <= n; i++) {
//       for (ll j = 1; j <= 2 * n; j++) {
//         dp[i][j] += b[j - 1] - b[c[j] - 1];
//         dp[i][j] %= mod;
//         if (i == 1 && j <= a[1]) {
//           dp[i][j] = 1;
//         } else if (i == 1) {
//           dp[i][j] = 0;
//         }
//         if ((j) / 2 > i - 1) {
//           dp[i][j] = 0;
//         }

//         if (i == n && j >= a[m]) {
//           ans += dp[i][j];
//           ans %= mod;
//         }
//       }
//       for (ll j = 1; j <= 2 * n; j++) {
//         b[j] = dp[i][j];
//         b[j] += b[j - 1];
//         b[j] %= mod;
//       }
//     }
//     for (ll i = 1; i <= 2 * n; i++) {
//       c[i] = 0;
//       a[i] = 0;
//       b[i] = 0;
//     }
//     ans %= mod;
//     ans += mod;
//     ans %= mod;
//     cout << ans << "\n";
//   }
//   return 0;
// }
// /*
//   3
//   2 3
//   4 5 6 7
//   2 1
//   6 6 6 6
//   6 6
//   9 9 8 2 4 4 3 5 3 3 1 4
//  */
