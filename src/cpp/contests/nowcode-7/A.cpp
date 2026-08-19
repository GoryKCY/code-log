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
using ll=long long;
ll a[200009];
    ll b[200009];
int32_t main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  
  int tt = 1, _ = 0;
  std::cin >> tt;
  while (tt-- and ++_)
  {ll n;cin>>n;
    for(ll i=1;i<=n;i++){cin>>a[i];}
    ll e=(1LL<<32);
    e--;
  
  ll sum=0;
    for(ll i=30;i>=0;i--)
    {  ll e=(1LL<<(i+1));
    e--;e+=sum;ll ok=1;
    ll e1=e;e1-=(1LL<<i);//if(i==0){cout<<e1<<" ";}
    for(ll j=1;j<=n;j++){b[j]=a[j];}
      for(ll j=1;j<=n;j++)
      {ll x=b[j]-(b[j]&e1); 
       
        ll mn=1e18;
          if(x>=b[j-1]){mn=min(mn,x);}
        for(ll k=31;k>=0;k--)
        {if((1LL<<k)&e1){
if(x+(1LL<<k)>=b[j-1]){
  mn=min(mn,x+(1LL<<k));
}
else{
  x+=(1LL<<k);
}
        }
        }
if(mn==1e18){ok=0;}
b[j]=mn;
      }
    //  if(i==0){cout<<ok<<" ";}
      if(ok){}
      else{sum+=(1LL<<i);}
    }
    cout<<sum<<"\n";
    for(ll i=1;i<=n;i++){a[i]=0;}


  }

  return 0;
} 