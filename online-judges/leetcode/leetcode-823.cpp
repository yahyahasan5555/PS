using ll = long long;
const int MOD {(int) 1e9 + 7};
int arr_size;
unordered_map<int, int> mp;

class Solution {
private:
       ll collect(int root_idx,  vector<int>& arr, vector<int>& memo) {

              auto& ret {memo[root_idx]};
              if(ret != -1)
                     return ret;

              ll cnt {1};
              for(int i {root_idx + 1}; i < arr_size; ++i) {
                     int second_val {arr[root_idx] / arr[i]};

                     if(1LL * arr[i] * second_val != arr[root_idx])
                            continue; 
                     
                     if(!second_val)
                            break;
              
                     if(mp.count(second_val)) {                            
                            cnt += ((collect(i, arr, memo)%MOD) * (collect(mp[second_val], arr, memo)%MOD))%MOD;
                            cnt %= MOD;
                     }
              }      

              return ret = cnt%MOD;
       }
public:
       int numFactoredBinaryTrees(vector<int>& arr) {
              arr_size = (int) arr.size();

              sort(arr.rbegin(), arr.rend());
              
              mp.clear();
              for(int i {}; i < arr_size; ++i)
                     mp[arr[i]] = i;
              
              vector<int> memo(arr_size + 1, -1);
              ll res {};

              for(int root_idx {}; root_idx < arr_size; ++root_idx)
                     res += collect(root_idx, arr, memo), 
                     res %= MOD;

              return (int) res;
       }
};

