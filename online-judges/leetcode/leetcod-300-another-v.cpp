// LIS - DP
// Time: O(N^2)
// Memory: O(N).
class Solution {
private:
       // Brute-forces the answer to includes the passed index.
       // so its definition may be: return the LIS from this index with taking it.
       int LIS(int idx, const vector<int>& nums, vector<int>& memorize) {
              if(idx == (int) nums.size())
                     return 0;

              int& ret {memorize[idx]};
              if(ret != -1)
                     return ret;

              // Brute-force all the answers
              // try all valid children
              ret = 0;
              for(int j {idx + 1}; j < (int) nums.size(); ++j)
                     if(nums[j] > nums[idx])
                            ret = max(ret, LIS(j, nums, memorize));
              
              ret += 1; // include current value.
              return ret;
       }
public:
       int lengthOfLIS(vector<int>& nums) {
              int n {(int) nums.size()};
              int res {};
              vector<int> mem(n, -1);
              
              // Try all the values as a starting points, and maximize 'em.
              for(int i {}; i < n; ++i)
                     res = max(res, LIS(i, nums, mem)); 
              
              return res;
       }
};