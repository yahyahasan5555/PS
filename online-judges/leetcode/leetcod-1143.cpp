// Time: O(NM), where N = |text1| and M = |text2|
// Space: O(MN)

class Solution {
public:
       static int LCS(int idx1, int idx2, const string& s1, const string& s2, vector<vector<int>>& mem) {
              if(idx1 == (int) s1.size() || idx2 == (int) s2.size())
                     return 0;

              auto& ret {mem[idx1][idx2]};
              if(ret != -1)
                     return ret;

              if(s1[idx1] == s2[idx2])
                     return ret = 1 + LCS(idx1 + 1, idx2 + 1, s1, s2, mem);

              int ch1 {LCS(idx1 + 1, idx2, s1, s2, mem)};
              int ch2 {LCS(idx1, idx2 + 1, s1, s2, mem)};

              return ret = max(ch1, ch2);
       }

       int longestCommonSubsequence(string text1, string text2) {
              vector<vector<int>> memorize(text1.size(), vector<int>(text2.size(), -1));
              return LCS(0, 0, text1, text2, memorize);
       }
};
