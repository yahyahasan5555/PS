
const int MAX_SUM {5000 + 1};
const int MAX_N {300 + 1};
int memo[MAX_N][MAX_SUM];

vector<int> nums;

// O(N * MAX_VAL)
int collect(int idx, int remain) {
       if(idx == (int) nums.size())
              return !remain;

       int& ret {memo[idx][remain]};
       if(ret != -1)
              return ret;

       int cnt = 0;
       // collect from the current value if u can
              
       if(remain - nums[idx] >= 0)
              cnt += collect(idx, remain - nums[idx]);
       
       cnt += collect(idx + 1, remain);

       return ret = cnt;
}

class Solution {
public:
       int change(int amount, vector<int>& coins) {
              if(!amount)
                     return 1;
                     
              memset(memo, -1, sizeof(memo));
              nums = coins;

              return collect(0, amount);
       }
};