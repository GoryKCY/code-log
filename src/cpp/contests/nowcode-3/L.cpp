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
struct node{
  int x;
  int y;
  int h;
  bool operator<(const node a)const{
    return h<a.h;
  }
};
int dx[]={-1,0,1,0};
int dy[]={0,1,0,-1};
void solve() {  
  int n,m;
  cin>>n>>m;
  vector<vector<int>>grid(n+1,vector<int>(m+1)),ans(n+1,vector<int>(m+1));
  for(int i=1;i<=n;i++){
    for(int j=1;j<=m;j++){
      cin>>grid[i][j];
    }
  }
  priority_queue<node>q;
  for(int i=1;i<=n;i++){
    for(int j=1;j<=m;j++){
     q.push({i,j,grid[i][j]});
    }
  }
  while(!q.empty()){
    auto [x,y,h]=q.top();
    q.pop();
    int ok=0;
    for(int i=0;i<4;i++){
      int nx=x+dx[i],ny=y+dy[i];
      if(nx<1||nx>n||ny<1||ny>m)continue;
      if(ans[nx][ny]==2){
        ok=1;
      }
    }
    if(ok){ans[x][y]=1;}
    else{ans[x][y]=2;}
  }
  int qq;cin>>qq;
  while(qq--)
  {int x1,y1;cin>>x1>>y1;
    if(ans[x1][y1]==1){cout<<"\n";}
    else{cout<<"\n";}


  }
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