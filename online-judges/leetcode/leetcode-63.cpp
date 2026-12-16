using vi = vector<int>;
using vvi = vector<vi>;

// Time O(N * M)
class Solution {
private:
    static bool valid(int r, int c, const vvi& grid) {
        return   r < (int) grid.size() && c < (int) grid[0].size();
    }

    int collect(int r, int c, const vvi& grid, vvi& dp) {
            if(!valid(r, c, grid) || grid[r][c])    
                return 0;

            if(r == (int) grid.size() - 1 && c == (int) grid[0].size() - 1)
                return 1;

            int& ret {dp[r][c]};
            if(ret != -1)
                return ret;

            return ret = collect(r + 1, c, grid, dp) + collect(r, c + 1, grid, dp);
    }
public:
    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        vvi dp(obstacleGrid.size(), vi(obstacleGrid[0].size(), -1));
        return collect(0, 0, obstacleGrid, dp);
    }
};
