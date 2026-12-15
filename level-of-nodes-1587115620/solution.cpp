class Solution {
  public:
    using vi = vector<int>;
    int nodeLevel(vector<vi> &adj, int x) {
      int n = adj.size();
      vi vis(n, 0);
      queue<int> q;

      q.push(0);
      vis[0] = 1;
      int level = 0;

      while (!q.empty()) {
        int sz = q.size();

        while (sz--) {
          int node = q.front();
          q.pop();

          if (node == x)
            return level;

          for (auto it : adj[node]) {
            if (!vis[it]) {
              vis[it] = 1;
              q.push(it);
            }
          }
        }
        level++;
      }

      return -1;
    }
};