#include<bits/stdc++.h>

#define Fast                ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
#define print(v)            for(auto& x: v) cout << x << ' '; cout << endl;
#define read(v)             for(auto& x: v) cin >> x;
#define sz(v)               ((int)((v).size()))
#define all(v)              ((v).begin()), ((v).end())
#define pb                  push_back

//    /\_/\
//   (= ._.)
//   / >  \>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vvi = vector<vi>;

vector<int> luckies;
void collect(ll n = 0) {
       if(n > 1e9)
              return;

       // 3 cases:
       // 1. take it as a lucky number:
       if(n) luckies.push_back(n);
       //2. add 4:
       collect(n*10 + 4);
       //3. add 7:
       collect(n*10 + 7);
}

void testCase(void) {
       collect();
       sort(luckies.begin(), luckies.end());

       int n; cin >> n;
       cout << int(upper_bound(luckies.begin(), luckies.end(), n) - luckies.begin()) << endl;
}

signed main() {
       #ifndef ONLINE_JUDGE
              freopen("in.txt", "r", stdin);
       #endif
       Fast


       testCase();
       return 0;
}