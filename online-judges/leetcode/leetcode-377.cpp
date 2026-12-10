
const int MAXVAL {1000 + 1};
int memo[MAXVAL];

// O(N * MAX_VAL) Time.
int collect(int remains, const vector<int>& vals) {
       if(!remains)
              return 1;
       

       int& ret {memo[remains]};
       if(ret != -1) 
              return ret;

       int cnt {};
       for(auto& val: vals)
              if(remains >= val)
                     cnt += collect(remains - val, vals);

       return ret = cnt;
}

class Solution {
public:
       int combinationSum4(vector<int>& nums, int target) {
              memset(memo, -1, sizeof(memo));

              return collect(target, nums);      
       }
};
