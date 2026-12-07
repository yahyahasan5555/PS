// Time: O(n), Space O(N)
class Solution {
private:
    int min_cost(int idx, bool can_leave, const vector<int>& cost, vector<vector<int>>& mem) {
        if(idx == (int) cost.size())
            return 0;

        int& ret {mem[idx][can_leave]};
        if(ret != -1)  
            return ret;

        // Take or Leave if u can:
        // 1. Take it:
        int ch1 {cost[idx] + min_cost(idx + 1, true, cost, mem)};

        // 2. Leave if u can:
        int ch2 {INT_MAX};
        if(can_leave)
            ch2 = min_cost(idx + 1, false, cost, mem);

        return ret = min(ch1, ch2);
    }
public:
    int minCostClimbingStairs(vector<int>& cost) {
        vector<vector<int>> memoize(cost.size(), vector<int>(2, -1));

        return min_cost(0, true, cost, memoize);
    }
};
