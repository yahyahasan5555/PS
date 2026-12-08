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
int memo[MAX_PEARL][MAX_PEARL];

vector<int> pearls;
vector<int> costs;

/*
 * This is a diff answer than the previous one of the problem.
 * It follows 'Take Or Leave' DP approach (try all possible choices)
 *
 * bcz I can calculate the 'sum_so_far' variable (sum the pearls from st_idx to end_idx)
 * so I don't need to memorize it, so the time still O(N^2) not O(N^3),
 * and can I replace it(sum_so_far variable) with an accumulation/prefix sum array.
 * 
 * Time: O(N^2)
 * Space: O(N^2)
 */

int min_cost(int st_idx, int end_idx, int sum_so_far) {
       if(end_idx >= (int) costs.size())
              return 0;

       int& ret {memo[st_idx][end_idx]};
       if(ret != -1)
              return ret;

       // I've 2 choices here:
       // 1. Take [st_idx, end_idx] as a group and add the min_cost() of the range [end_idx + 1, n - 1]
       sum_so_far += pearls[end_idx];
       int group_cost {costs[end_idx] * (sum_so_far + 10)};
       int remain_cost {min_cost(end_idx + 1, end_idx + 1, 0)};
       int full_cost {group_cost + remain_cost};

       // don't split this range as a group and expand it from [st_idx, end_idx] to [st_idx, end_idx + 1]
       int contain_cost {INT_MAX};
       if(end_idx + 1 < (int ) costs.size())
              contain_cost = min_cost(st_idx, end_idx + 1, sum_so_far);

       return ret = min(full_cost, contain_cost);
}


void testCase(void) {
       int n; cin >> n;
       
       pearls.assign(n, 0);
       costs.assign(n, 0);
       memset(memo, -1, sizeof(memo));

       for(int i {}; i < n; ++i) 
              cin >> pearls[i] >> costs[i];

       

       cout << min_cost(0, 0, 0) << endl;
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