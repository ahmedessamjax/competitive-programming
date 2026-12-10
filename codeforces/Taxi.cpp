// problem name: Taxi
// problem link: https://codeforces.com/contest/158/problem/B
#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define ull unsigned long long
#define uint unsigned int
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define vci vector<int>
#define vcll vector<long long>
#define mapii map<int, int>
#define mapsi map<string, int>
#define unmapii unordered_map<int, int>
#define unmapsi unordered_map<string, int>
#define vcstr vector<string>
#define all(x) (x).begin(), (x).end()
#define ring(i, a, b) for (int i = a; i < b; i++)
#define ringr(i, a, b) for (int i = a; i > b; i--)
#define rings(i, a, b, step) for (int i = a; i < b; i += step)
#define sz(n) (n).size()
#define ln cout << '\n'
#define clr(mem, i) memset(mem, i, sizeof(mem))

void solve() {
  int n;
  cin >> n;
  int arr[5] = {0};
  ring(i, 0, n) {
    int x;
    cin >> x;
    arr[x]++;
  }
  int ans = arr[4];
  ans += min(arr[3], arr[1]);
  int mn3_1 = min(arr[1], arr[3]);
  arr[3] -= mn3_1;
  arr[1] -= mn3_1;
  ans += arr[3];
  ans += (arr[2] / 2);
  arr[2] = (arr[2] & 1) ? 1 : 0;
  if (arr[2])
    arr[1] -= 2, ans++;
  arr[1] = max(0, arr[1]);
  ans += ((3 + arr[1]) / 4);
  cout << ans << '\n';
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  int t = 1;
  // cin >> t;
  while (t--) {
    solve();
  }
}