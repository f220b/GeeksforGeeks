class Solution {
  public:
    bool solve(int node, vector<vector<int>> &adj, vector<int> &color, int m) {
      if (node == adj.size())
        return true;

      for (int c = 1; c <= m; c++) {
        bool valid = true;

        for (int neighbor : adj[node]) {
          if (color[neighbor] == c) {
            valid = false;
            break;
          }
        }

        if (valid) {
          color[node] = c;

          if (solve(node + 1, adj, color, m))
            return true;

          color[node] = 0;
        }
      }

      return false;
    }

    bool graphColoring(vector<vector<int>> &adj, int m) {
      int V = adj.size();
      vector<int> color(V, 0);

      return solve(0, adj, color, m);
    }
};