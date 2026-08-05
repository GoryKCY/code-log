#include <bits/stdc++.h>
using namespace std;

#define int long long 
#define ll long long


int32_t main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);

  int tt = 1;
  // cin >> tt;
  while (tt --) {
    ll x=79;ll p=7;
  for(ll i=2;i<=100;i++)
  {
    for(ll j=2;j<=100;j++)
    {if(i>j*p){continue;}
    if(i*i%(j*p+1)==p){cout<<i<<" "<<j<<"\n";}
      
    }
  }



  }

  return 0;
}