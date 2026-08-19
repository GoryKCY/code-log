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

void solve(){
  int n;
  cin>>n;
  map<int,int>mp;
  for(int i=0;i<n;i++){
    int x;
    cin>>x;
    mp[x]++;
  }
  if(mp.size()>=4){
    cout<<"NO"<<"\n";
  }else{
    cout<<"YES"<<"\n";
  }
}
    
int32_t main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  
  int tt = 1, _ = 0;
  // std::cin >> tt;
  // int lst = 0;
  while (tt-- and ++_){
    solve();
  }
    // solve();

  return 0;
} 