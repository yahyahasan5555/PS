// O(N) for both Time and Space Complexity
class Solution {
private:
    int max_amount(int cur_idx, const vector<int>& nums, vector<int>& mem) {
        if(cur_idx >= (int) nums.size())
            return 0;

        int& ret {mem[cur_idx]};
        if(ret != -1)
            return ret;

        // Take or leave:
        // 1. Leave:
        int ch1 {max_amount(cur_idx + 1, nums, mem)};

        // 2. take it:
        int ch2 {nums[cur_idx] + max_amount(cur_idx + 2, nums, mem)};

        return ret = max(ch1, ch2);
    }
public:
    int rob(vector<int>& nums) {
        vector<int> mem(nums.size() + 1, -1);
        return max_amount(0, nums, mem);
    }
};