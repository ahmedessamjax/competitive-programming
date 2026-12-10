// problem name: T-primes
// problem link: https://codeforces.com/contest/230/problem/B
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

bool is_prime(int n) {
  if (n == 2)
    return true;
  if (!(n & 1) || n <= 1)
    return false;
  for (int i = 3; i * i <= n; i++) {
    if (n % i == 0)
      return false;
  }
  return true;
}

void solve() {
  int n;
  cin >> n;
  vector<bool> ans;
  while (n--) {
    ll x;
    cin >> x;
    if ((ll)sqrt(x) * (ll)sqrt(x) == x && is_prime(sqrt(x)))
      ans.push_back(1);
    else 
    ans.push_back(0);
  }
  for(auto item: ans){
    if(item) cout << "YES\n";
    else cout << "NO\n";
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