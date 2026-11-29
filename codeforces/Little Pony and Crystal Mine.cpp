// problem name: Little Pony and Crystal Mine
// problem link: https://codeforces.com/contest/454/problem/A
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
  int n; cin >> n;
  int D = 1;
  int stars ;
  while(D < n){
    stars = n - D;
    ring(i,0,stars/2) cout << "*";
    ring(i,0,D) cout << 'D';
    ring(i,0,stars/2) cout << "*";
    ln;
    D+=2;
  }
  while(D > 0){
    stars = n - D;
    ring(i,0,stars/2) cout << "*";
    ring(i,0,D) cout << 'D';
    ring(i,0,stars/2) cout << "*";
    ln;
    D-=2;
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
