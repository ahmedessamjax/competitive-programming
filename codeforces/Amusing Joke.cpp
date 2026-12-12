// problem name: Amusing Joke
// problem link: https://codeforces.com/problemset/problem/141/A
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
  string s1, s2, ss;
  cin >> s1 >> s2 >> ss;
  int names[26], pile[26];
  clr(names, 0);
  clr(pile, 0);
  ring(i, 0, sz(s1)) names[s1[i] - 'A']++;
  ring(i, 0, sz(s2)) names[s2[i] - 'A']++;
  ring(i, 0, sz(ss)) { pile[ss[i] - 'A']++; }
  ring(i, 0, 26) {
    if (names[i] != pile[i]) {
      cout << "NO\n";
      return;
    }
  }
  cout << "YES\n";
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