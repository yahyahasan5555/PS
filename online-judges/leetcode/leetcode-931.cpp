using vvi = vector<vector<int>>;

// Time: O(N^2)
class Solution {
private:
       const int dr[3] {1, 1, 1};
       const int dc[3] {-1, 0, 1};

       static int is_valid(int r, int c, const vvi& grid) {
              return r < (int) grid.size() &&
                     c >= 0 && c < (int) grid.size();
       }

       int min_path(int r, int c, const vvi& mat, vvi& dp) {
              if(!is_valid(r, c, mat))
                     return INT_MAX;

              if(r == (int) mat.size() - 1)
                     return mat[r][c];

              int& ret {dp[r][c]};
              if(ret != -1)
                     return ret;
              
              ret = INT_MAX;
              for(int d {}; d < 3; ++d)
                     ret = min(ret, min_path(r + dr[d], c + dc[d], mat, dp));
              
              ret += mat[r][c];
              return  ret;
       }
public:
       int minFallingPathSum(vector<vector<int>>& matrix) {
              int n {(int) matrix.size()};
              vvi dp(n, vector<int>(n, -1));
              
              int res {INT_MAX};
              for(int i {}; i < n; ++i)
                     res = min(res, min_path(0, i, matrix, dp));
              
              return res;
       }
};
