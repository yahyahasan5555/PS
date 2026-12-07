// Time: O(N^2)
// Space: O(N^2)
class Solution {
private:
    int max_amount(int cur_idx, int prev_idx, const vector<int>& nums, vector<vector<int>>& mem) {
        if(cur_idx == (int) nums.size())
            return 0;

        int& ret {mem[cur_idx][prev_idx]};
        if(ret != -1)
            return ret;

        // Take or leave:
        // 1. Leave:
        int ch1 {max_amount(cur_idx + 1, prev_idx, nums, mem)};

        // 2. take if u can:
        int ch2 {};
        if(prev_idx == (int) nums.size() || prev_idx + 1 != cur_idx)
            ch2 = nums[cur_idx] + max_amount(cur_idx + 1, cur_idx, nums, mem);

        return ret = max(ch1, ch2);
    }
public:
    int rob(vector<int>& nums) {
        vector<vector<int>> mem(nums.size(), vector<int>(nums.size() + 1, -1));
        return max_amount(0, (int) nums.size(), nums, mem);
    }
};