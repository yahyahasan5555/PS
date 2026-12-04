#include <vector>
#include <iostream>

using namespace std;

// Time: O(N*M), Where N = |nums| and M = sum all the numbers
// Space: O(N*M) also.
class Solution {
private:
       bool can_partition(int idx, int sum1, int sum2, const vector<int>& nums, vector<vector<int>>& mem) {
              if(idx == (int) nums.size())
                     return sum1 == sum2;

              int& ret {mem[idx][sum1]};
              if(ret != -1)
                     return ret;

              // I've 2 choices here:
              // Choice 1: add to group 1:
              if(can_partition(idx + 1, sum1 + nums[idx], sum2, nums, mem))
                     return ret = true;

              // Choice 2: add to group 2
              return ret = can_partition(idx + 1, sum1, sum2 + nums[idx], nums, mem);
       }
public:
       bool canPartition(vector<int>& nums) {
              vector<vector<int>> memorize(nums.size(), vector<int>(1e4 + 1, -1));
              return can_partition(0,0,0, nums, memorize);
       }
};

void testCase(void) {
       vector<int> nums = {1, 5, 11, 5};       
       vector<int> nums2 = {1, 2, 3, 5};

       cout << Solution().canPartition(nums) << '\n';
       cout << Solution().canPartition(nums2) << '\n';
}

signed main() {
       testCase();
       return 0;
}