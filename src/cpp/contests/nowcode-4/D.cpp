// @Author : GoryK
#include <bits/stdc++.h>
using namespace std;
using ll=long long;
#define int int64_t

#ifdef LOCAL
  #include "__DEBUG_TOOL.h"
#else 
  #define dbug(...)
#endif

// REGISTER_REFLECT()
ll a[2000009];
void solve() {
  int n;
  cin>>n;  
  if(n==1){
    cout<<1<<"\n";
    return;
  }
  if(n==2){
    cout<<1<<" "<<2<<"\n";
    return;
  }
  if(n==3){
    cout<<1<<" "<<3<<" "<<2<<"\n";
    return;
  }
  if(n==4){
    cout<<1<<" "<<3<<" "<<2<<" "<<4<<"\n";
    return;
  }
    ll k=0;
    if(n&1){
    ll p=2;
    ll p1=n-1;
    a[1]=1;a[n]=n;a[2]=(n+1)/2+1;
    ll p0=a[2];
    k=2;
    for(ll i=3;i<n;i++)
    {k++;
    if(k&1){
    a[k]=p;p++;
    }
    else{
      if(p1==p0){p1--;}
    a[k]=p1;p1--;
    }
    }

    }
    else{
    a[1]=1;a[2]=n/2+1;
    ll p=2;
    ll p1=n;
    ll p0=n/2+1;
    k=2;
    for(ll i=3;i<=n;i++)
    {k++;
    if(k&1){
    a[k]=p;p++;
    }
    else{
      if(p1==p0){p1--;}
    a[k]=p1;p1--;
    }
    }


    }

  

    for(ll i=1;i<=n;i++){
    cout<<a[i]<<" ";
    }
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