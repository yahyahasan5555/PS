const int MAX {100 + 1 + 2};
int memo[MAX][MAX];

vector<int> nums;

int partition(int start, int end) {
       if(start + 1 == end)
              return 0; 

       int& ret {memo[start][end]};
       if(ret != -1)
              return ret;

       int current_length {nums[end] - nums[start]};
       ret = INT_MAX;

       for(int split {start + 1}; split < end; ++split) {
              // ch1: split here:
              int left_part {partition(start, split)};
              int right_part {partition(split, end)};
              int split_cost {current_length + left_part + right_part};

              // ch2: don't split here, and continue

              ret = min(ret, split_cost);
       }

       return ret;
}

class Solution {
public:
       int minCost(int n, vector<int>& cuts) {
              sort(cuts.begin(), cuts.end());
              cuts.insert(cuts.begin(), 0);
              cuts.push_back(n);

              nums = cuts;
              memset(memo, -1, sizeof(memo));
              return partition(0, (int) nums.size() - 1);
       }
};
