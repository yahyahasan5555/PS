/*
 * This version is abit optimized than the first one
 * Time: O(N * SUM/2) instead of O(N * SUM) in the first version
 * Space: O(N * SUM/2) instead of..............
 * !NOTE: I wrote the MAX_N and MAX_SUM as a constant variables just for simplicity,
 * but their can be more dynamic. 
 */


const int MAX_N {200};
const int MAX_SUM {200 * 100};
int memory[MAX_N][MAX_SUM + 1];

vector<int> vals;

bool can_subset_sum(int idx, int target_so_far) {
       if(target_so_far < 0)
              return false;
       
       if(target_so_far == 0)
              return true;

       if(idx == (int) vals.size())
              return false;

       int& ret {memory[idx][target_so_far]};
       if(ret != -1)
              return ret;

       // Take or leave:
       // 1. leave:
       if(can_subset_sum(idx + 1, target_so_far))
              return ret = true;

       // 2. take it:
       return ret = can_subset_sum(idx + 1, target_so_far - vals[idx]);
}

// can you calculate this target from sum some of this values?
bool subset_sum(const vector<int>& nums, int target) {
       memset(memory, -1, sizeof(memory));
       vals = nums;

       return can_subset_sum(0, target);
}


class Solution {
public:
       bool canPartition(vector<int>& nums) {
              int sum {};
              for(int x: nums) sum += x;

              if(sum & 1) // I can't divide an odd number in two groups
                     return false;

              return subset_sum(nums, sum / 2);              
       }
};
