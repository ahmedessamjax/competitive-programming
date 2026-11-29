// problem name: Greg's Workout
// problem link: https://codeforces.com/contest/255/problem/A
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
  int n ; cin >> n;
  int arr[n];
  ring(i,0,n) cin >> arr[i];
  int bi = 0, chest = 0, back = 0;
  ring(i,0,n){
    if(i % 3 == 0) chest += arr[i];
    else if ((i-1)%3 == 0) bi += arr[i];
    else back += arr[i];
  }
  if(chest > bi && chest > back) cout << "chest";
  else if(chest < bi && bi > back) cout << "biceps";
  else cout << "back";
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
