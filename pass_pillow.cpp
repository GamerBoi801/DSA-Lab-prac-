#include <bits/stdc++.h>
using namespace std;

int main() {
  int n, t;
  cin >> n >> t;
  vector<int> a(n);
  for (int i = 1; i <= n; i++)
    a[i - 1] = i;
  cout << a[(t % n)] << endl;
  return 0;
}
