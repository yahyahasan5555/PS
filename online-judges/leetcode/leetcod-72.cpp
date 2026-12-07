using vvi = vector<vector<int>>;

// Time: O(N*M) While N = |word1|, and M = |word2|
// Space: O(N*M)
class Solution {
private:
       int min_distance(int idx1, int idx2, const string& s1, const string& s2, vvi& memoize) {
              if(idx1 == (int) s1.size())
                     return (int) s2.size() - idx2;

              if(idx2 == (int) s2.size())
                     return (int) s1.size() - idx1;

              auto& ret {memoize[idx1][idx2]};
              if(ret != -1)
                     return ret;

              if(s1[idx1] == s2[idx2])
                     return ret = min_distance(idx1 + 1, idx2 + 1, s1, s2, memoize);

              // 1. change
              int ch1 {1 + min_distance(idx1 + 1, idx2 + 1, s1, s2, memoize)};

              // 2. insert
              int ch2 {1 + min_distance(idx1, idx2 + 1, s1, s2, memoize)};

              // 3. delete
              int ch3 {1 + min_distance(idx1 + 1, idx2, s1, s2, memoize)};

              return ret = min(ch1, min(ch2, ch3));
       }
public:
       int minDistance(string word1, string word2) {
              int n {(int) word1.size()}, m {(int) word2.size()};
              vvi mem(n, vector<int>(m, -1));

              return min_distance(0, 0, word1, word2, mem);
       }
};

