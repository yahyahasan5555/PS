// Time: O(N LogN)
// Space: O(N)
class Solution {
private:
    int min_num(int n, vector<int>& memoize) {
        if(n <= 0)
            return 0;

        int& ret {memoize[n]};
        if(ret != -1)
            return ret;

        ret = INT_MAX;
        for(int i {1}; i*i <= n; ++i) 
            ret = min(ret, 1 + min_num(n - i*i, memoize));

        return ret;
    }
public:
    int numSquares(int n) {
        vector<int> mem(n + 1, -1);
        return min_num(n, mem);
    }
};