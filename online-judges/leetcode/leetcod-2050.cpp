#include<bits/stdc++.h>

using namespace std;
using vi = vector<int>;
using Graph = vector<vi>;

class Solution {
private:
       int topological_sort(const vector<int>& time, const Graph& graph) {
              int sz {int(graph.size())};
              
              // calculate in-degree
              vector<int> in_degree(sz);
              for(const auto& neighbors: graph)
                     for(int ch: neighbors)
                            ++in_degree[ch];

              queue<int> ready;
              vector<int> finish_time(sz);
              // BFS multi-sources (multiple starting points):
              for(int node {1}; node < sz; ++node) // 1-based
                     if(!in_degree[node])
                            ready.push(node),
                            finish_time[node] = time[node - 1];


              while(!ready.empty()) {
                     int sz {(int) ready.size()};

                     while(sz--) { // level-by-level to detect the max time in this level to take.
                            int cur {ready.front()};
                            ready.pop();

                            for(int neighbor: graph[cur]) {
                                   if(!--in_degree[neighbor])
                                          ready.push(neighbor);

                                   finish_time[neighbor] = max(
                                          finish_time[neighbor],
                                          finish_time[cur] + time[neighbor - 1]
                                   );
                            }
                     }

              }

              return *max_element(finish_time.begin(), finish_time.end());
       }
public:
       int minimumTime(int n, vector<vector<int>>& relations, vector<int>& time) {
              Graph graph(n + 1); // 1-based
              for(auto& edge: relations)
                     graph[edge[0]].push_back(edge[1]); // directed edge.

              return topological_sort(time, graph);
       }
};

void testCase(void) {
	int n = 9;
	vector<vector<int>> relations = {
		{2,7},{2,6},{3,6},{4,6},{7,6},{2,1},{3,1},{4,1},{6,1},{7,1},
		{3,8},{5,8},{7,8},{1,9},{2,9},{6,9},{7,9}
	};

	vector<int> time = {9,5,9,5,8,7,7,8,4};

	cout << Solution().minimumTime(n, relations, time) << endl;

}
signed main() {
       #ifndef ONLINE_JUDGE
              freopen("in.txt", "r", stdin);
       #endif


       testCase();
       return 0;
}