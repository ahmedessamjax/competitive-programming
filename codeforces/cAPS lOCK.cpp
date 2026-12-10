// problem name: cAPS lOCK
// problem link: https://codeforces.com/contest/131/problem/A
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
  bool allupper = true, allupperexceptfirst = false;
  string s;
  cin >> s;
  ring(i, 1, sz(s)) {
    if (s[i] >= 'a' and s[i] <= 'z')
      allupper = false;
  }
  if (allupper && s[0] >= 'a' and s[0] <= 'z')
    allupperexceptfirst = true;
  if (allupper && !allupperexceptfirst) {
    // cout << s[0] ;
    ring(i, 0, sz(s)) { cout << (char)tolower(s[i]); }
  } else if (!allupper) {
    cout << s;
  } else {
    cout << (char)toupper(s[0]);
    ring(i, 1, sz(s)) cout << (char)tolower(s[i]);
  }
  ln;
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