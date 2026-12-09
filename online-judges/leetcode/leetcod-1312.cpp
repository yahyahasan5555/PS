// Time: O(n^2)
// Space: O(n^2)

const int MAX {500 + 1};
int memo[MAX][MAX];
string str;


int min_cost(int l, int r) {
       if(l >= r)
              return 0;
       int& ret {memo[l][r]};
       if(ret != -1)
              return ret;

       // if the l and r equal continue to l + 1, r - 1
       // otherwise can I try to insert in the l and go to f(l, r - 1)
       // or trying to insert at r and recurse at (l + 1, r)
       if(str[l] == str[r])
              return ret = min_cost(l + 1, r - 1);


       // insert the str[r] character at 'l'
       int ch1 {1 + min_cost(l, r - 1)};

       int ch2 {1 + min_cost(l + 1, r)};

       return ret = min(ch1, ch2);
       
}

class Solution {
public:
    int minInsertions(string s) {
        memset(memo, -1, sizeof(memo));
        str = s;

        return min_cost(0, (int) s.size() - 1);
    }
};