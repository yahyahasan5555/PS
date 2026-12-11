//    /\_/\
//   (= ._.)
//   / >  \>

// O(MAX_N * MAX_AMOUNT) Time and Space complexity.
class Solution {
private:
       int recurse(int idx, int remains,vector<vector<int>>& memo, const vector<int>& coins) {              
              if(!remains)
                     return 1;
              
              if(idx == (int) coins.size())
                     return 0;

              auto& ret {memo[idx][remains]};
              if(ret != -1)
                     return ret;
              
              // Case 1: Leave:
              int ch1 {recurse(idx + 1, remains, memo, coins)};

              // Case 2: take it again and again and again..., if u can:
              int ch2 {};
              if(coins[idx] <= remains)
                     ch2 = recurse(idx, remains - coins[idx], memo, coins);
              
              // actually there is another recurrence that takes current value and recurces at the next index,
              // but the above 2 cases cover it together .
              return ret = ch1 + ch2;
       }
public:
       int change(int amount, vector<int>& coins) {
              int sz {(int) coins.size()};

              vector<vector<int>> memo(sz + 1, vector<int>(amount + 1, -1));       
              return recurse(0, amount, memo, coins);
       }
};      
