// https://leetcode.com/problems/longest-increasing-subsequence/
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

// LIS
class Solution {
private:
       int INF;

       // Time: O(n^2)
       // Memory: O(n^2) extra space for memorize matrix and O(n) max depth of stack calls = total O(N^2).
       int LIS(int cur_idx, int prev_taken_idx, const vector<int>& nums, vector<vector<int>>& mem) {
              if(cur_idx == (int) nums.size())
                     return 0;

              // cur_idx not the first one, 
              // and we calculated its value with this prev before?
              if(prev_taken_idx != INF && mem[cur_idx][prev_taken_idx] != -1)
                     return mem[cur_idx][prev_taken_idx];

              // Take or Leave algo.
              // 1. Leave it:
              int ch1 {LIS(cur_idx + 1, prev_taken_idx, nums, mem)};

              // 2. Take if can!
              int ch2 {};
              if(prev_taken_idx == INF || nums[cur_idx] > nums[prev_taken_idx])
                     ch2 = 1 + LIS(cur_idx + 1, cur_idx, nums, mem);

              return mem[cur_idx][prev_taken_idx] = max(ch1, ch2);
       }
public:
       int lengthOfLIS(vector<int>& nums) {
              int n {(int) nums.size()};
              this->INF = n;

              vector<vector<int>> memorize(n, vector<int>(INF + 1, -1));      
              return LIS(0, INF, nums, memorize);
       }
};

void testCase(void) {
       vector<int> nums = {10, 9, 2, 5, 3, 7, 101, 18};
       cout << Solution().lengthOfLIS(nums) << endl;
}

signed main() {
       #ifndef ONLINE_JUDGE
              freopen("in.txt", "r", stdin);
       #endif
       Fast


       testCase();
       return 0;
}