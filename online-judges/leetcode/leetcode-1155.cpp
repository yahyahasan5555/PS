// Time: O(MAX_N * MAX_TARGET * MAX_K)
const int MOD {(int) 1e9 + 7};

class Solution {
private:
       int collect(  int rest_dices, int rest_target, const int k, 
                     vector<vector<int>>& memo ) {
              if(!rest_target)
                     return !rest_dices;
              
              if(!rest_dices)
                     return 0;
              
              int& ret {memo[rest_dices][rest_target]};
              if(ret != -1)
                     return ret;
              
              int cnt {};
              for(int i {1}; i <= k; ++i) {
                     if(rest_target >= i){
                            cnt += (collect(rest_dices - 1, rest_target - i, k, memo) % MOD);
                            cnt %= MOD;
                     }
              }

              return ret = cnt;
       }
public:
       int numRollsToTarget(int n, int k, int target) {
              vector<vector<int>> memo(n + 1, vector<int>(target + 1, -1));
              return collect(n, target, k, memo);
       }
};

