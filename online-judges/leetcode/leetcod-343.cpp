// Time: O(N^2)
// Space: O(N)

class Solution {
private:
    int int_break(int n, vector<int>& mem) {
        if(n <= 0)
            return 0;

        if(mem[n] != -1)
            return mem[n];

        mem[n] = n; // itself without any split
        for(int i {1}; i < n; ++i)
            mem[n] = max(mem[n], i * int_break(n - i, mem));

        return mem[n];
    }
public:
    int integerBreak(int n) {
        if(n == 2 || n == 3)
            return n - 1;

        vector<int> mem(n + 1, -1);
        return int_break(n, mem);
    }
};