// problem name: Lucky?
// problem link: https://codeforces.com/problemset/problem/1676/A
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
#define sz(n) (int)(n).size()
#define ln cout << '\n'
#define clr(mem, i) memset(mem, i, sizeof(mem))
template <typename... Args> void print(Args... args) {
  ((cout << args << " "), ...);
  ln;
}

void solve() {
  string s;
  cin >> s;
  stringstream ss(s);
  char a, b, c;
  ss >> a >> b >> c;
  int suma = a - '0' + b - '0' + c - '0';
  ss >> a >> b >> c;
  int sumb = a-'0' + b-'0' + c-'0';
  if (suma == sumb)
    cout << "YES\n";
  else
    cout << "NO\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  int t = 1;
  cin >> t;
  while (t--) {
    solve();
  }
}