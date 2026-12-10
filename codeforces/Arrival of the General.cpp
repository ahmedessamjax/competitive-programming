// problem name: Arrival of the General
// problem link: https://codeforces.com/problemset/problem/144/A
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
  int arr[n];
  int mn = 500, mx = -500;
  int mnIdx = -1, mxIdx = -1;
  ring(i, 0, n) {
    cin >> arr[i];
    if (arr[i] <= mn) {
      mn = arr[i];
      mnIdx = i;
    }
    if (arr[i] > mx) {
      mx = arr[i];
      mxIdx = i;
    }
  }
  if (mn == mx)
    cout << 0 << '\n';
  else {
    int ans = (n-1) - mnIdx + mxIdx;
    if(mnIdx < mxIdx) ans--;
    cout << ans << '\n';
  }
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