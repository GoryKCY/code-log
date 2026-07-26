// @Author : GoryK
#include <bits/stdc++.h>
using namespace std;

#define int int64_t

#ifdef LOCAL
  #include "__DEBUG_TOOL.h"
#else 
  #define dbug(...)
#endif

struct point {
  int x;
  int y;
};
int f(point a,point b,point c){
  int dx1=c.x-a.x,dy1=c.y-a.y,dx2=c.x-b.x,dy2=c.y-b.y;
  return dx1*dy2-dx2*dy1;
}
void solve() {  
  int n;
  cin >> n;
  vector<point> a(n + 1);
  for (int i = 1; i <= n; i++){
    cin >> a[i].x >> a[i].y;
  }
  for(int i=3;i<=n;i++){
    if(f(a[i-2],a[i-1],a[i])>0){
      cout<<"LEFT"<<" ";
    }else if(f(a[i-2],a[i-1],a[i])==0){
      cout<<"STRAIGHT"<<" ";
    }else{
      cout<<"RIGHT"<<" ";
    }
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