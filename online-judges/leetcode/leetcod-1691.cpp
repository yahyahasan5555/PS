using vi = vector<int>;
using vvi = vector<vi>;



// Time: O(N^2)
// Space: O(N^2)

class Solution {
private:
       // Returns the maximum height of cuboids from cur_idx to the last of the array.
       int max_height(int cur_idx, int prev_idx, vvi& memoize, const vvi& cuboids) {
              if(cur_idx == (int) cuboids.size())
                     return 0;

              int& ret {memoize[cur_idx][prev_idx]};
              if(ret != -1)
                     return ret;

              // 1.Leave:
              int ch1 {max_height(cur_idx + 1, prev_idx, memoize, cuboids)};
              
              // 2. Take if u can:
              int ch2 {};
              if(    prev_idx == (int) cuboids.size() ||
                     cuboids[cur_idx][0] <= cuboids[prev_idx][0] && 
                     cuboids[cur_idx][1] <= cuboids[prev_idx][1] &&
                     cuboids[cur_idx][2] <= cuboids[prev_idx][2]
              ) ch2 = cuboids[cur_idx][2] + max_height(cur_idx + 1, cur_idx, memoize, cuboids);

              
              return ret = max(ch1, ch2);
       }
public:
       int maxHeight(vector<vector<int>>& cuboids) {
              for(vi& inner: cuboids)
                     sort(inner.begin(), inner.end());
              
              sort(cuboids.rbegin(), cuboids.rend());

              vvi memoize(cuboids.size(), vi(cuboids.size() + 1, -1));
              
              return max_height(0, (int) cuboids.size(), memoize, cuboids); 
       }
};
