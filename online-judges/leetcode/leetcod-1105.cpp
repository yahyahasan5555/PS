// Time: O(N^2)
// Space: O(N).

const int MAX {1000 + 1};
int memo[MAX];

vector<vector<int>> bks;
int shelf_width;

// return the minimum height ordering from this index to the end of the array.
int min_height(int idx) {
       if(idx == (int) bks.size())
              return 0; // there are no more books to add its height.

       auto& ret {memo[idx]};
       if(ret != -1)
              return ret;

       // there are 2 choices in this recurrence
       // ch1: split at this index.
       // ch2: expand the group if u can:


       int width_so_far {};
       int max_height {};
       ret = INT_MAX; // initial height to minimize later.

       for(int b {idx}; b < (int) bks.size(); ++b) {
              if(width_so_far + bks[b][0] > shelf_width)
                     break; // I can't add more, bcz I should respect their order.
                     
              width_so_far += bks[b][0];
              max_height = max(max_height, bks[b][1]);

              // ch1: split here:
              int ch1 {max_height + min_height(b + 1)};

              // ch2: continue and expand the current group
              // continue;

              ret = min(ret, ch1);
       }

       return ret;
}


class Solution {
public:
       int minHeightShelves(vector<vector<int>>& books, int shelfWidth) {
              bks = books;
              shelf_width = shelfWidth;
              memset(memo, -1, sizeof(memo));
              
              return min_height(0);
       }
};
