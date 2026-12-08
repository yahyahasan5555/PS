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

// Time: O(N^2)
// Space: (N)

const int MAX_PEARL {100 + 1};
int memo[MAX_PEARL];

vector<int> pearls_prefix_sum;
vector<int> costs;

int cost_range(int from, int to) {
       if(from == 0)
              return pearls_prefix_sum[to];

       return pearls_prefix_sum[to] - pearls_prefix_sum[from - 1];
}

// LIS Approach - Enumerate the Choices 
// returning the minimum cost from 'cur_idx' pearl to the last of the array (tries all groups from cur_idx to n-1)
int min_cost(int cur_idx) {
       if(cur_idx == (int) costs.size())
              return 0;

       int& ret {memo[cur_idx]};
       if(ret != -1)
              return ret;

       ret = INT_MAX;
       for(int i {cur_idx}; i < (int) costs.size(); ++i) {
              // the cost of this group:
              int cost {costs[i] * (10 + cost_range(cur_idx, i))};

              ret = min(ret, cost + min_cost(i + 1));
       }
       
       return ret;
}


void testCase(void) {
       int n; cin >> n;
       
       pearls_prefix_sum.assign(n, 0);
       costs.assign(n, 0);
       memset(memo, -1, sizeof(memo));

       for(int i {}; i < n; ++i) {
              cin >> pearls_prefix_sum[i] >> costs[i];

              if(i) pearls_prefix_sum[i] += pearls_prefix_sum[i - 1];
       }

       cout << min_cost(0) << endl;
}

signed main() {
       #ifndef ONLINE_JUDGE
              freopen("in.txt", "r", stdin);
       #endif
       Fast
       
       int t; cin >> t;
       while(t--)
              testCase();
       return 0;
}