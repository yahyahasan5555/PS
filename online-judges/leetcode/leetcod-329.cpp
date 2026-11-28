using Graph = vector<vector<int>>;
class Solution {
private:
       struct Node {
              int r, c;

              Node() = default;
              Node(int r, int c): r(r), c(c) {}
       };

       const int dr[4] {1, -1, 0, 0};
       const int dc[4] {0, 0, -1, 1};

       bool is_valid(Node node, const Graph& matrix) {
              return node.r >= 0 && node.r < (int) matrix.size() && node.c >= 0 && node.c < (int) matrix[0].size();
       }

       // returns the neighbors' node and its in-degree.
       pair<vector<Node>, int> neighbors(Node node, const Graph& matrix) { 
              vector<Node> neighbors; // edges (out-degrees).
              int in_degree {};

              for(int d {}; d < 4; ++d) {
                     Node new_node(node.r + dr[d], node.c + dc[d]);
                     
                     if(is_valid(new_node, matrix)) {
                            if(matrix[node.r][node.c] > matrix[new_node.r][new_node.c])
                                   ++in_degree;
                            else if(matrix[node.r][node.c] < matrix[new_node.r][new_node.c])
                                   neighbors.push_back(new_node);
                            // else m1 == m2 --> No edges.
                     }
              }

              return make_pair(neighbors, in_degree);
       }


       int topological_sort_longest_path(const Graph& matrix) {
              int    rows {(int) matrix.size()}, 
                     cols {(int) matrix[0].size()};

              vector<vector<int>> in_degrees(rows, vector<int>(cols));
              queue<Node> ready;

              // push the nodes with in-degree = 0 to be starting nodes (BFS multi-sources)
              for(int r {}; r < rows; ++r) {
                     for(int c {}; c < cols; ++c) {
                            in_degrees[r][c] = neighbors(Node(r,c), matrix).second;

                            if(!in_degrees[r][c])
                                   ready.push(Node(r, c));
                     }
              }

              int levels {};
              while(!ready.empty()) {
                     int sz {(int) ready.size()};
                     while(sz--) {
                            Node cur {ready.front()};
                            ready.pop();

                            auto children {neighbors(cur, matrix).first};
                            for(Node& ch: children) {
                                   if(!--in_degrees[ch.r][ch.c])
                                          ready.push(ch);
                            }
                     }
                     ++levels;
              }

              return levels;
       }
public:
       int longestIncreasingPath(vector<vector<int>>& matrix) {
              return topological_sort_longest_path(matrix);       
       }
};