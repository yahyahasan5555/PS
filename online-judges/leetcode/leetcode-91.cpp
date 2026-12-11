// O(N) Time and Space.
const int MAX {100 + 1};
int memo[MAX];
string str;

bool can_take_2(int idx) {
       if(idx + 1 == str.size()) 
              return false;

       int f {str[idx] - '0'};
       int s {str[idx + 1] - '0'};

       int mul {10 * f + s};
       return mul >= 1 && mul <= 26;
      
}

int collect(int idx) {
       if(idx == (int) str.size())
              return 1;

       if(str[idx] == '0')  
              return 0;
       
       int& ret {memo[idx]};
       if(ret != -1)
              return ret;
       
       // ch1: take it
       int ch1 {collect(idx + 1)};

       // ch2: take 2
       int ch2 {};
       if(can_take_2(idx))
            ch2 = collect(idx + 2);

       return ret = ch1+ch2;      
}

class Solution {
public:
       int numDecodings(string& s) {
              memset(memo, -1, sizeof(memo));
              str = s;

              return collect(0);
       }
};
