// https://atcoder.jp/contests/dp/tasks/dp_d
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

const int MAXN {101};
const int MAXW {(int) 1e5 + 1};

ll dp[MAXN][MAXW];

int n, mx_w;
vector<ll> w, v;

// returns the MAXIMUM sum of values in range [idx, n - 1] with this 'left_weight' at 'idx'
ll max_sum(int idx, int left_weight) {
       if(idx == n)
              return 0;

       ll& ret {dp[idx][left_weight]};
       if(ret != -1)
              return ret;
       
       // 1. Leave:
       ll ch1 {max_sum(idx + 1, left_weight)};

       // 2. take it, ONLY if it fits:
       ll ch2 {};
       if(w[idx] <= left_weight)
              ch2 = v[idx] + max_sum(idx + 1, left_weight - w[idx]);
       
       return ret = max(ch1, ch2);
}
       
void testCase(void) {
       cin >> n >> mx_w;
       v.resize(n), w.resize(n);
       for(int i {}; i < n; ++i) cin >> w[i] >> v[i];

       memset(dp, -1, sizeof(dp));
       cout << max_sum(0, mx_w) << '\n';
}

signed main() {
       Fast


       testCase();

       return 0;
}
