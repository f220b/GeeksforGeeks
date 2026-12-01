class Solution {
  public:
    bool isCycle(vector<vector<int>> &adj) {
      int V = adj.size();
      vector<int> vis(V, 0);

      for (int i = 0; i < V; i++) {
        if (!vis[i]) {
          queue<pair<int, int>> q;
          q.push({i, -1});
          vis[i] = 1;

          while (!q.empty()) {
            auto [node, parent] = q.front();
            q.pop();

            for (auto adjNode : adj[node]) {
              if (!vis[adjNode]) {
                vis[adjNode] = 1;
                q.push({adjNode, node});
              } else if (adjNode != parent) {
                return true;
              }
            }
          }
        }
      }

      return false;
    }
};