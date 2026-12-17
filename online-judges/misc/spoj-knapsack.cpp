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

vvi memorize;
// recursion-based answer:
// try all possible choices then maximum at the end.
int knapsack(int cur_idx, int left_weight, vi& w, vi& v) {
       if(cur_idx == (int) w.size()) 
              return 0;
       
       if(memorize[cur_idx][left_weight] != -1)
              return memorize[cur_idx][left_weight];

       // Take or Leave algo.
       //1. Leave:
       int ch1 {knapsack(cur_idx + 1, left_weight, w, v)};

       // 2. Take if possible:
       int ch2 {};
       if(w[cur_idx] <= left_weight)
              ch2 = v[cur_idx] + knapsack(cur_idx + 1, left_weight - w[cur_idx], w, v);

       return memorize[cur_idx][left_weight] = max(ch1, ch2);
}

void testCase(void) {
       int limit, n; cin >> limit >> n;
       memorize.assign(n, vi(limit + 1, -1)); // mem[max_idx][max_weight]

       vi w(n), v(n);
       for(int i {}; i < n; ++i)
              cin >> w[i] >> v[i];
       
       cout << knapsack(0, limit, w, v) << endl;
}

signed main() {
       // #ifndef ONLINE_JUDGE
       //        freopen("in.txt", "r", stdin);
       // #endif
       Fast


       testCase();
       return 0;
}
