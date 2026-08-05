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
  cin>>n;
  if(n==2){
    cout<<1<<" "<<2<<"\n";
    return;
  }
  if(n==3||n==4||n==6){
    cout<<"-1\n";
    return;
  }
  vector<int>a(n+1);
  for(int i=1;i<=n;i++)a[i]=i;
  int temp=n;
  bool flag=true;
  for(int i=2;i*i<=(n-1);i++){
    if((n-1)%i==0){
      flag=false;
      break;
    }
  }
  if(flag){
    swap(a[n],a[n-3]);
    swap(a[n-1],a[n-2]);
  }
  for(int i=1;i<=n;i++)cout<<a[i]<<" ";
  cout<<"\n";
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