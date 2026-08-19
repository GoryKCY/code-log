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
  int ans=(n+1)/2;
  for(int i=2;i*i<=n;i++){
    int temp=n-i*i+1;
    ans+=(temp/(i+i*i))*i;
    if(temp%(i+i*i)){
      ans+=min(i,temp%(i+i*i));
    }
  }
  cout<<ans<<"\n";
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