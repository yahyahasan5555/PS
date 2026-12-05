// Time: O(n^2)
// Space: O(n^2)

class Solution {
private:
       // Left
       int LDSL(int idx, int prev_idx, const vector<int>& num, vector<vector<int>>& mem) {
              if(idx < 0)
                     return 0;

              int n {(int) num.size()};
              int& ret {mem[idx][prev_idx]};
              if(ret != n)
                     return ret;

              // Take or leave:
              // 1. Leave:

              int ch1 {LDSL(idx - 1, prev_idx, num, mem)};

              // 2. take if u can:
              int ch2 {};
              if(num[prev_idx] > num[idx])
                     ch2 = 1 + LDSL(idx - 1, idx, num, mem);
                     
              return ret = max(ch1, ch2);
       }

       int LDSR(int idx, int prev_idx, const vector<int>& num, vector<vector<int>>& mem) {
              if(idx == (int) num.size())
                     return 0;

              int n {(int) num.size()};
              int& ret {mem[idx][prev_idx]};
              if(ret != n) 
                     return ret;

              int ch1 {LDSR(idx + 1, prev_idx, num, mem)};

              int ch2 {};
              if(num[prev_idx] > num[idx])
                     ch2 = 1 + LDSR(idx + 1, idx, num, mem);

              return ret = max(ch1, ch2);
       }
public:
       int minimumMountainRemovals(vector<int>& nums) {
              int n {(int) nums.size()};
              
              vector<int> lds_left(n);
              vector<vector<int>> mem(n, vector<int>(n + 1, n));

              for(int i {1}; i < n - 1; ++i) 
                     lds_left[i] = 1 + LDSL(i - 1, i, nums, mem);

              
              vector<int> lds_right(n);
              mem.assign(n, vector<int>(n + 1, n));
              for(int i {1}; i < n - 1; ++i) 
                     lds_right[i] = 1 + LDSR(i + 1, i, nums, mem);
              

              int mx_seq {};
              for(int i {1}; i < n - 1; ++i) {
                     int seq_len {
                            lds_left[i] == 1 || lds_right[i] == 1 ? 0:
                            lds_left[i] + lds_right[i] - 1
                     };

                     mx_seq = max(mx_seq, seq_len);
              }

              return n - mx_seq;
       }
};
