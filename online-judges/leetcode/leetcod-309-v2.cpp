enum State {
       COOLDOWN,
       CAN_BUY,
       CAN_SELL
};

class Solution {
private:
       int max_profit(int idx,State cur_state,
                            const vector<int>& prices, vector<vector<int>>& mem) {
              if(idx == (int) prices.size())
                     return 0;

              int& ret {mem[idx][cur_state]};
              if(ret != -1)
                     return ret;

              // I've 3 choices:
              // 1. Do Nothing: (note: if the cur state was cooldown after this call will change to be can_buy)
              int ch1 {
                     max_profit(
                            idx + 1, 
                            cur_state == COOLDOWN? CAN_BUY: cur_state,
                            prices,
                            mem
                     )
              };

              // 2. Buy if u can:
              int ch2 {};
              if(cur_state == CAN_BUY)
                     ch2 = max_profit(idx + 1, CAN_SELL, prices, mem) - prices[idx];

              // 3. Sell if u can:
              int ch3 {};
              if(cur_state == CAN_SELL)
                     ch3 = prices[idx] + max_profit(idx + 1, COOLDOWN, prices, mem);

              return ret = max(ch1, max(ch2, ch3));
       }
public:
       int maxProfit(vector<int>& prices) {
              vector<vector<int>> memoization(prices.size(), vector<int>(3, -1));
              return max_profit(0, CAN_BUY, prices, memoization);
       }
};
