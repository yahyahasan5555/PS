
// LeetCode 332
// DP Counting Approach
// O(MAX_N * MAX_AMOUNT) Time and space complexity.
class Solution {
private:
       int min_cnt(int cur_idx, int remains, vector<vector<int>>& mem, const vector<int>& coins) {
              if(!remains)
                     return 0;
              
              if(cur_idx == (int) coins.size())
                     return INT_MAX;

              //  cout << "Something\n";

              int& ret {mem[cur_idx][remains]};
              if(ret != -1)
                     return ret;
              
              // leave:
              int ch1 {min_cnt(cur_idx + 1, remains, mem, coins)};

              // take
              int ch2 {INT_MAX};
              if(remains >= coins[cur_idx] && min_cnt(cur_idx, remains - coins[cur_idx], mem, coins) != INT_MAX)
                     ch2 = 1 + min_cnt(cur_idx, remains - coins[cur_idx], mem, coins);
              
              return ret = min(ch2, ch1);
       }
public:
       int coinChange(vector<int>& coins, int amount) {
              vector<vector<int>> mem(coins.size(), vector<int>(amount + 1, -1));

              int res {min_cnt(0, amount, mem, coins)};
              return res != INT_MAX ? res : -1;
       }
};

