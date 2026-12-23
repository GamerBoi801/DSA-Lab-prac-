#include <bits/stdc++.h>
using namespace std;

int main() {
  int n, k;
  cin >> n >> k;

  int i = 1;
  int c = 0;
  while (i <= n) {
    c = (c + k) % i;
    i++;
  }
  cout << c + 1 << endl;
  return 0;
}
