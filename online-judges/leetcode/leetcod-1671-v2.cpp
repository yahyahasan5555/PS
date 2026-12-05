// Time: O(n^2)
// memory: O(n)

const int MAX {1000 + 1};
int memory_lds[MAX];
int memory_lis[MAX];

vector<int> vals;

// length of LDS starting from the current index.
int LDS_START(int cur_idx) {
       if(cur_idx == (int) vals.size())
              return 0;

       int& ret {memory_lds[cur_idx]};
       if(ret != -1)
              return ret;

       ret = 0;
       for(int ch {cur_idx + 1}; ch < (int) vals.size(); ++ch)
              if(vals[ch] < vals[cur_idx])
                     ret = max(ret, LDS_START(ch));

       ret += 1;
       return ret;
}

// Find the length of LIS ending with current index.
int LIS_END(int cur_idx) {
       if(cur_idx == -1)
              return 0;

       int& ret {memory_lis[cur_idx]};
       if(ret != -1)
              return ret;

       ret = 0;
       for(int prev {cur_idx - 1}; prev >= 0; --prev)
              if(vals[prev] < vals[cur_idx])
                     ret = max(ret, LIS_END(prev));

       ret += 1;
       return ret;
}

class Solution {
public:
       int minimumMountainRemovals(vector<int>& nums) {
              vals = nums;
              int sz {(int ) nums.size()};

              memset(memory_lds, -1, sizeof(memory_lds));
              memset(memory_lis, -1, sizeof(memory_lis));

              int longest_path {};
              for(int i {1}; i < sz - 1; ++i) {
                     int lds_st {LDS_START(i)};
                     if(lds_st == 1) continue;

                     int lis_end {LIS_END(i)};
                     if(lis_end == 1) continue;

                     longest_path = max(longest_path, lds_st + lis_end - 1);
              }      

              return sz - longest_path;
       }
};
