// REVERSE THINKING TECHNIQUE
// Time: O(n^3)
// Space: O(n^2)

const int MAX {300 + 1 + 2};
int memo[MAX][MAX];

int recurse(int start, int end, const vector<int>& nums) {
       if(start >= end)
              return 0;

       int& ret {memo[start][end]};
       if(ret != -1)
              return ret;

       // will try to multiply all the indices within this range each individual one as a pivot 
       ret = 0;
       for(int pivot {start + 1}; pivot < end; ++pivot) {
              // ch1: take this one:
              int ch1 {     
                            nums[start] * nums[end] * nums[pivot] + 
                            recurse(start, pivot, nums) +
                            recurse(pivot, end, nums)
                     };

              ret = max(ret, ch1);

              // ch2 let it now, and take other one.
       }

       return ret;
}

class Solution {
public:
       int maxCoins(vector<int>& nums) {
              // insert dummy boundaries with ones:
              nums.insert(nums.begin(), 1);
              nums.push_back(1);
              memset(memo, -1, sizeof(memo));
              
              // Start recursing from the dummy boundaries
              return recurse(0, (int) nums.size() - 1, nums);
       }
};
