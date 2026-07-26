#include  <bits/stdc++.h>
using namespace std;

#define ifs ifstream
#define info(a) string(istreambuf_iterator<char>(a), {})
#define sys system

int main() {
  cout << "S: " << "\n";
  for (int i = 1; i <= 100; i ++) {
    sys("gen.exe > in.txt");
    double mb = clock();
    sys("A.exe < in.txt > my.out");
    double me = clock();
    int tim = (me - mb) / CLOCKS_PER_SEC; 
    sys("bru.exe < in.txt > std.out");
  
    ifs in("in.txt"), my("my.out"), std("std.out");
  
    if (tim > 2.0) {
      cout << "TLE ON TEST CASE: " << i << "\n";
      cout << info(in) << "\n";
      cout << info(my) << "\n";
      cout << info(std) << "\n";
    } else if (sys("dc my.out std.out > nul")) {
      cout << "WA ON TEST CASE: " << i << "\n";
      cout << info(in) << "\n";
      cout << info(my) << "\n";
      cout << info(std) << "\n";
    } else {
      cout << "AC ON TEST CASE: " << i << "\n";
    }
  }
  return 0;
}