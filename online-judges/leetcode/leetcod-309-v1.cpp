// https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-cooldown/
/*
 * Restrictions:
       * I can't sell a stock if I don't have one
       * I can't buy or sell a stock on the next day I sall in it
       * Should have always maximum 1 stock.
 * Choices:
       *      Buy the stock (If I doesn't have one & doesn't breaks the constraint)
       *      Sell a Stock (If i already own one & matches the restrictions)
       *      Do nothing
 */

// time: O(n)
// space: O(n)
class Solution {
private:
       int max_profit(int idx, bool have_stocks, bool is_cooldown,
                            const vector<int>& prices, vector<vector<vector<int>>>& mem) {
              if(idx == (int) prices.size())
                     return 0;

              auto& ret {mem[idx][have_stocks][is_cooldown]};
              if(ret != -1)
                     return ret;
              
              // I've 3 cases here:
              // Do nothing:
              int ch1 {max_profit(idx + 1, have_stocks, false, prices, mem)};

              // buy this stock if u doesn't have:
              int ch2 {};
              if(!have_stocks && !is_cooldown)
                     ch2 = max_profit(idx + 1, true, false, prices, mem) - prices[idx]; 

              // sell if you can:
              int ch3 {};
              if(have_stocks && !is_cooldown)
                     ch3 = prices[idx] + max_profit(idx + 1, false, true, prices, mem);
                     
              return ret = max(ch1, max(ch2, ch3));      
       }
public:
       int maxProfit(vector<int>& prices) {
              vector<vector<vector<int>>> memoization
              (prices.size(), vector<vector<int>>(2, vector<int>(2, -1)));

              return max_profit(0, 0, 0, prices, memoization);
       }
};
