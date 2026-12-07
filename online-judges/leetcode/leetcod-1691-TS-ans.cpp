using vi = vector<int>;
using vvi = vector<vi>;
using Graph = vector<unordered_set<int>>;

void add_directed_edge(Graph& graph, int from, int to) {
       graph[from].insert(to);
}


// Time: O(N^2)
// Space: O(E + V)
class Solution {
private:
       int topological_sort(vvi& cuboids) {
              int sz {(int) cuboids.size()};
              
              for(vi& rect: cuboids)
                     sort(rect.begin(), rect.end());

              // build the graph:
              Graph adj(sz);
              vi in_degree(sz, 0);

              for(int i {}; i < sz; ++i) {
                     for(int j {}; j < sz; ++j) {
                            // if can I put rect[i] on rect[j]
                            // then there is an edge from i to j
                            if(    i != j &&
                                   cuboids[i][0] <= cuboids[j][0] &&
                                   cuboids[i][1] <= cuboids[j][1] &&
                                   cuboids[i][2] <= cuboids[j][2] &&
                                   !adj[j].count(i) ) {

                                   add_directed_edge(adj, i, j);
                                   ++in_degree[j];
                            }
                     }
              }

              
              // height array and assign each rectangle with its initial height:
              vector<int> max_h(sz);
              for(int i {}; i < sz; ++i)
                     max_h[i] = cuboids[i][2];


              // Classical topological sort (Khan's algo)
              queue<int> q;
              for(int i {}; i < sz; ++i)
                     if(!in_degree[i])
                            q.push(i);

              while(!q.empty()) {
                     int cur {q.front()};
                     q.pop();

                     for(int ch: adj[cur]) {
                            if(!--in_degree[ch])
                                   q.push(ch);

                            max_h[ch] = max(max_h[ch], max_h[cur] + cuboids[ch][2]);
                     }
              }
              
              return *max_element(max_h.begin(), max_h.end());
       }
public:
       int maxHeight(vector<vector<int>>& cuboids) {
              return topological_sort(cuboids);
       }
};