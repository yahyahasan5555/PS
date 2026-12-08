// https://leetcode.com/problems/longest-palindromic-substring/

// Time: O(N^2)
// Space: O(N) of stack calls + O(N^2) for memo matrix so the total is O(N^2) Auxilary space.
class Solution {
private:
       bool is_palindrome(int l_idx, int r_idx, const string& str, vector<vector<int>>& memo) const {
              if(l_idx >= r_idx)
                     return true;

              int& ret {memo[l_idx][r_idx]};
              if(ret != -1)
                     return ret;

              return ret = str[l_idx] == str[r_idx] && is_palindrome(l_idx + 1, r_idx - 1, str, memo);
       }
public:
       string longestPalindrome(string s) {
              int sz {(int) s.size()};

              if(sz <= 1)
                     return s;

              vector<vector<int>> memo(s.size(), vector<int>(s.size(), -1));
              int mx_pal {-1}, l_idx {-1}, r_idx {-1};
              for(int i {}; i < sz; ++i)
              for(int j {i}; j < sz; ++j)
                     if(is_palindrome(i, j, s, memo)) {
                     int len {j - i + 1};
                     if(len > mx_pal)
                            mx_pal = len,
                            l_idx = i,
                            r_idx = j;
                     }

              return s.substr(l_idx, r_idx - l_idx + 1);
       }
};