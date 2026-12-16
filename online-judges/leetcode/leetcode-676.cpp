using ll = long long;
using vvl = vector<vector<ll>>;

class Solution {
private:
    const vector<int> dr {1, -1, 0, 0};
    const vector<int> dc {0, 0, 1, -1};
    const int MOD {(int) 1e9 + 7};

    static bool is_valid(int r, int c, int n, int m) {
        return r >= 0 && r < n && c >= 0 && c < m;
    }

    // O(N M MOVIES)
    int collect(int r, int c, int left_moves, int n, int m, vector<vector<vector<ll>>>& dp) {
        if(!is_valid(r, c, n, m))
            return 1;

        if(!left_moves)
            return 0;

        ll& ret {dp[r][c][left_moves]};
        if(ret != -1)
            return ret;

        ll cnt {};
        for(int i {}; i < 4; ++i)
            cnt += collect(r + dr[i], c + dc[i], left_moves - 1, n, m, dp) % MOD,
            cnt %= MOD;

        return ret = cnt % MOD;
    }
public:
    int findPaths(int m, int n, int maxMove, int startRow, int startColumn) {
        vector<vector<vector<ll>>> dp(m, vector<vector<ll>>(n, vector<ll>(maxMove + 1, -1)));
        return collect(startRow, startColumn, maxMove, m, n, dp);
    }
};
