// Time: O(N*K)
// Space: O(N)

const int MAX {500 + 1};
int memo[MAX];

vector<int> nums;
int group;

int max_sum(int idx) {
       if(idx == (int) nums.size())
              return 0;

       int& ret {memo[idx]};
       if(ret != -1)
              return ret;

       // there are 2 choices:
       // 1: split the group here
       // 2: expand the group with more values

       int max_element {};
       for(int i {idx}; i < (group + idx) && i < (int) nums.size(); ++i) {
              max_element = max(max_element, nums[i]);

              // ch1: split here:
              int max_sum_group {(i - idx + 1) * max_element};
              int ch1 {max_sum_group + max_sum(i + 1)};

              // ch2: expand the current group with more values
              // so keep it loops

              ret = max(ret, ch1);
       }

       return ret;
}

class Solution {
public:
       int maxSumAfterPartitioning(vector<int>& arr, int k) {
              group = k;
              nums = arr;
              memset(memo, -1, sizeof(memo));

              return max_sum(0);
       }
};